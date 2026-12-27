#include <Arduino.h>
#include <esp32-hal-rgb-led.h>
#include <WiFi.h>
#include <esp_wifi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <Preferences.h>
#include <ArduinoJson.h>
#include <MD_Parola.h>
#include "roots.h"
#include "ui.h"
#include "studio_ui.h"
#include "startup_display.h"
#include "dashboard_http.h"
#include "reconnect.h"

MD_Parola matrix(MD_MAX72XX::FC16_HW,4,6,5,4); // DIN, CLK, CS, modules
constexpr uint16_t port=80;
DashboardServer server(port);
Preferences prefs;
struct Settings {
  char list[3001],ssid[33],pass[64],reserved[129] /* preserve NVS layout */;
  uint16_t minutes=5;
} cfg, draft;
struct Quote {
  char symbol[16];
  float price,change;
  uint32_t stamp;
  const char *error;
} quotes[300];
struct Job { uint32_t version; int index; char symbol[16]; };
struct Result { uint32_t version; int index; float price,change; uint32_t stamp; const char *error; };
QueueHandle_t jobs,results;
int count=0,cursor=0,slide=0;
uint32_t cycleStart=0,version=0,due=0,lastStart=0,blockedUntil=0;
bool busy=false,blocked=false,started=false;
char banner[96];
StartupDisplay startup;
char lastAddress[22]={},addressBanner[22]={};
bool showingAddress=false;
struct Screen { uint8_t speed=5, brightness=1, mode=1; } screen;
uint8_t phase=0;
Quote snapshot{};
bool restartScreen=false;
uint16_t stepMs(){return 135-10*screen.speed;}
// Compact 4-column digits leave room for cents on a 32-column display.
const uint8_t numbers[10][5]={
 {4,62,65,65,62},{3,66,127,64,0},{4,98,81,73,70},{4,34,65,73,54},
 {4,24,20,18,127},{4,39,69,69,57},{4,62,73,73,50},{4,1,113,9,7},
 {4,54,73,73,54},{4,38,73,73,62}};
const uint8_t point[]={1,64};
bool valid(Screen v){return v.speed>=1&&v.speed<=10&&v.brightness>=1&&v.brightness<=4&&v.mode<=1;}
bool testingWifi=false;
uint32_t bootId;
bool localWrite(){
  String host=server.client().localIP().toString();
  return (server.hostHeader()==host || server.hostHeader()==host+":80") && server.header("X-Tape")=="1";
}
void displaySettings(){
  if(!localWrite()){server.send(403,"text/plain","Use the device IP.");return;}
  // A second client may have updated another form since the last poll.
  bool style=server.hasArg("mode"),levels=server.hasArg("speed");
  if((!style && !levels) || levels!=server.hasArg("brightness") || server.args()!=int(style)+2*int(levels))
    return server.send(400,"text/plain","Invalid display fields.");
  Screen next=screen;
  for(const char *k:{"speed","brightness","mode"}){
    if(!server.hasArg(k))continue;
    String v=server.arg(k);
    if(!v.length() || v.length()>2 || String(v.toInt())!=v){
      server.send(400,"text/plain","Invalid setting.");return;
    }
  }
  if(levels){
    next.speed=server.arg("speed").toInt();
    next.brightness=server.arg("brightness").toInt();
  }
  if(style)next.mode=server.arg("mode").toInt();
  if(!valid(next)){server.send(400,"text/plain","Setting out of range.");return;}
  if(prefs.putBytes("screen",&next,sizeof next)!=sizeof next){server.send(500,"text/plain","Storage error.");return;}
  screen=next;
  restartScreen=true;
  server.send(200,"text/plain","Display settings saved.");
}
bool online(){return WiFi.status()==WL_CONNECTED;}
bool synced(){return time(nullptr)>1700000000;}
#include "update.h"
#include "features.h"
// Keep the setup hotspot and station on narrow 2.4 GHz channels.
// Set the station width only after enabling STA, including USB provisioning.
void narrowChannel(wifi_interface_t iface){
  const auto result=esp_wifi_set_bandwidth(iface,WIFI_BW_HT20);
  if(result!=ESP_OK)Serial.printf("Wi-Fi bandwidth fallback: %d\n",int(result));
}
ReconnectGate reconnectGate;
void joinStation(const char *ssid,const char *password){
  reconnectGate.reset();
  WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);
  WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
  narrowChannel(WIFI_IF_STA);
  WiFi.begin(ssid,password);
}
#include "uart_setup.h"
#include "content.h"
#include "buses.h"
#include "weather.h"
#include "tools_ui_api.h"
#include "mirror.h"
void restartDevice(){
  if(!localWrite() || server.arg("confirm")!="restart")
    return server.send(403,"text/plain","Confirm restart from the device dashboard.");
  if(testingWifi || updater::handle || updater::allowed || updater::reboot)
    return server.send(409,"text/plain","Device busy. Try again shortly.");
  server.send(200,"text/plain","Restarting. Waiting for the device...");
  updater::reboot=millis()+1200;
}
bool admin(){return server.client().localIP()==WiFi.softAPIP() && (server.hostHeader()=="192.168.4.1" || server.hostHeader()=="192.168.4.1:80");}
const char *status(){
  if(testingWifi)return "Testing Wi-Fi";
  if(!*cfg.ssid)return "Set up Wi-Fi";
  if(!online())return "Wi-Fi offline";
  if(panel::current.mode!=panel::Stocks && !count)return "Connected";
  if(!count)return "Watchlist empty";
  if(!synced())return "Syncing clock";
  if(buses::active()||weather::active())return "Connected";
  if(blocked)return "Quote limit · paused for 60 s";
  return busy?"Fetching quotes":"Connected";
}
bool parseList(const char *p,bool apply){
  int n=0;
  while(*p){
    const char *start=p;
    if(*p<'A'||*p>'Z'||n>=300)return false;
    while(*p&&*p!=','){
      if(!isupper((unsigned char)*p)&&!isdigit((unsigned char)*p)&&*p!='.'&&*p!='-')return false;
      if(++p-start>15)return false;
    }
    if(apply){
      Quote &q=quotes[n];q={};memcpy(q.symbol,start,p-start);q.error="Pending";
    }
    n++;
    if(*p && !*++p)return false;
  }
  if(apply){phase=0;count=n;cursor=slide=0;due=millis();version++;}
  return n<=draft.minutes*30;
}
void save(){
  auto fail=[](const char *s){server.send(400,"text/plain",s);};
  if(!localWrite()){server.send(403,"text/plain","Open the dashboard by device IP.");return;}
  if(testingWifi || updater::reboot)return server.send(409,"text/plain","Device busy. Try again shortly.");
  draft=cfg;
  String symbols=server.arg("list"),ssid=server.arg("ssid"),pass=server.arg("pass");
  const bool watch=server.hasArg("list"),wifi=server.hasArg("ssid");
  if(watch!=server.hasArg("minutes") || wifi!=server.hasArg("pass") ||
     server.args()!=2*(int(watch)+int(wifi)) || (!watch && !ssid.length()))
    return fail("Invalid settings fields.");
  if(watch){
    String interval=server.arg("minutes");
    long m=interval.toInt();
    if(m<1||m>1440||String(m)!=interval||symbols.length()>3000)return fail("Check interval and list size.");
    draft.minutes=m;
    if(!parseList(symbols.c_str(),false))return fail("Check symbols or increase interval.");
    symbols.toCharArray(draft.list,sizeof draft.list);
  }
  if(ssid.length()>32||pass.length()>63||(pass.length()&&(!ssid.length()||pass.length()<8)))return fail("Check network name and password.");
  if((ssid.length()||pass.length())&&!admin()){
    server.send(403,"text/plain","Wi-Fi settings require the setup network.");return;
  }
  if(ssid.length()){
    memset(draft.ssid,0,sizeof draft.ssid);memset(draft.pass,0,sizeof draft.pass);
    ssid.toCharArray(draft.ssid,sizeof draft.ssid);pass.toCharArray(draft.pass,sizeof draft.pass);
  }
  memset(draft.reserved,0,sizeof draft.reserved);
  if(prefs.putBytes("config",&draft,sizeof draft)!=sizeof draft)return fail("Storage error.");
  cfg=draft;
  if(watch)parseList(cfg.list,true);
  server.send(200,"text/plain",watch?"Saved. Quotes refresh automatically.":"Wi-Fi saved. Connecting…");
  if(ssid.length()){WiFi.mode(WIFI_AP_STA);WiFi.disconnect();joinStation(cfg.ssid,cfg.pass);configTime(0,0,"pool.ntp.org","time.google.com");}
}
void state(){
  auto *reply=dashboard::acquire(server,4096+strlen(cfg.list)+86*count);
  if(!reply)return;
  String &chunk=reply->json;
  chunk="{\"admin\":";chunk+=(admin()?"true":"false");
  chunk+=",\"firmware\":\"1.1.2\",\"wifi\":{\"txLimitDbm\":";
  int8_t power=0;
  wifi_ps_type_t ps;
  wifi_bandwidth_t bw;
  if(esp_wifi_get_max_tx_power(&power)==ESP_OK)chunk+=String(power/4.0f,2);
  else chunk+="null";
  chunk+=",\"powerSave\":";
  if(esp_wifi_get_ps(&ps)==ESP_OK)chunk+=(ps==WIFI_PS_NONE?"false":"true");
  else chunk+="null";
  chunk+=",\"widthMHz\":";
  if(online() && esp_wifi_get_bandwidth(WIFI_IF_STA,&bw)==ESP_OK)chunk+=(bw==WIFI_BW_HT20?20:40);
  else chunk+="null";
  chunk+="}";
  extraState(chunk);
  buses::state(chunk);
  weather::state(chunk);apps::state(chunk);
  chunk+=",\"active\":";chunk+=int(panel::current.mode);
  chunk+=",\"lastAddress\":\"";chunk+=lastAddress;chunk+='"';
  chunk+=",\"boot\":";chunk+=bootId;
  chunk+=",\"speed\":";chunk+=int(screen.speed);
  chunk+=",\"brightness\":";chunk+=int(screen.brightness);
  chunk+=",\"mode\":";chunk+=int(screen.mode);
  chunk+=",\"ready\":";chunk+=(*cfg.ssid?"true":"false");
  chunk+=",\"status\":\"";chunk+=status();
  if(online()){chunk+=" · ";chunk+=WiFi.localIP().toString();chunk+=":80";}
  chunk+="\",\"list\":\"";chunk+=cfg.list;chunk+="\",\"minutes\":";chunk+=cfg.minutes;chunk+=",\"rows\":[";
  for(int i=0;i<count;i++){
    Quote &q=quotes[i];
    if(i)chunk+=',';
    chunk+="[\"";chunk+=q.symbol;chunk+="\",";chunk+=String(q.price,2);chunk+=',';
    chunk+=isfinite(q.change)?String(q.change,2):String("null");
    chunk+=',';chunk+=q.stamp;chunk+=",\"";chunk+=q.error?q.error:"";chunk+="\"]";
  }
  chunk+="]}";reply->finishJSON();
}
void fetchTask(void*){
  Job j;
  for(;;){
    xQueueReceive(jobs,&j,portMAX_DELAY);
    Result r={j.version,j.index,0,NAN,0,"Network or TLS error"};
    if(j.index==-2){
      r.error=weather::fetch(uint8_t(j.symbol[0]));
      xQueueSend(results,&r,portMAX_DELAY);
      continue;
    }
    if(j.index==-1){
      r.error=buses::fetch(j.symbol);
      xQueueSend(results,&r,portMAX_DELAY);
      continue;
    }
    WiFiClientSecure client;client.setCACert(roots);client.setHandshakeTimeout(10);
    HTTPClient http;http.useHTTP10(true);http.setTimeout(8000);
    http.setUserAgent("Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36");
    if(http.begin(client,String("https://query1.finance.yahoo.com/v8/finance/chart/")+j.symbol+"?interval=1d&range=1d")){
      http.addHeader("Accept-Encoding","identity");
      int code=http.GET();
      if(code==200){
        StaticJsonDocument<512> filter;
        auto fields=filter["chart"]["result"][0]["meta"].to<JsonObject>();
        for(auto k:{"regularMarketPrice","regularMarketTime","chartPreviousClose","regularMarketChangePercent","currency"})fields[k]=true;
        StaticJsonDocument<1024> d;
        auto err=deserializeJson(d,http.getStream(),DeserializationOption::Filter(filter));
        auto meta=d["chart"]["result"][0]["meta"];
        r.error=err?"Invalid response":"No quote";
        if(!err && meta["regularMarketPrice"].as<float>()>0 && meta["regularMarketTime"].as<uint32_t>()){
          if(meta["currency"]=="USD"){
            r.price=meta["regularMarketPrice"];r.stamp=meta["regularMarketTime"];
            float prev=meta["chartPreviousClose"]|0.0f;
            r.change=meta["regularMarketChangePercent"]|(prev>0?(r.price/prev-1)*100:NAN);
            r.error=nullptr;
          }else r.error="USD symbols only";
        }
      }else if(code==429)r.error="Rate limited";
      else if(code==404)r.error="Symbol not found";
      else if(code>0)r.error="Quote service unavailable";
      http.end();
    }
    xQueueSend(results,&r,portMAX_DELAY);
  }
}
void schedule(){
  uint32_t now=millis();
  buses::syncStop(now);weather::sync(now);
  Result r;
  if(xQueueReceive(results,&r,0)){
    busy=false;
    if(r.index==-2)weather::accept(r.version,r.error,now);
    else if(r.index==-1)buses::accept(r.version,r.error,now);
    else if(r.error&&!strcmp(r.error,"Rate limited")){blocked=true;blockedUntil=now+60000;}
    if(r.version==version && r.index>=0 && r.index<count){
      Quote &q=quotes[r.index];
      q.error=r.error;
      if(!r.error){q.price=r.price;q.change=r.change;q.stamp=r.stamp;}
    }
  }
  if(blocked && int32_t(now-blockedUntil)>=0)blocked=false;
  if(busy||!online()||!synced()||testingWifi||updater::reboot||updater::handle||updater::allowed)return;
  if(weather::active() && int32_t(now-weather::due)>=0){
    Job j={weather::generation,-2,{}};
    j.symbol[0]=char(weather::area);
    busy=true;
    xQueueSend(jobs,&j,portMAX_DELAY);
    return;
  }
  if(buses::active() && int32_t(now-buses::nextFetch)>=0){
    Job j={buses::generation,-1,{}};
    strcpy(j.symbol,buses::stop);
    buses::nextFetch=now+30000;
    busy=true;
    xQueueSend(jobs,&j,portMAX_DELAY);
    return;
  }
  if(blocked||!count||int32_t(now-due)<0||(started && now-lastStart<2000))return;
  Job j={version,cursor,{}};strcpy(j.symbol,quotes[cursor].symbol);
  if(cursor==0)cycleStart=now;
  cursor=(cursor+1)%count;
  lastStart=now;started=busy=true;due=cursor?now+2000:cycleStart+cfg.minutes*60000UL;
  xQueueSend(jobs,&j,portMAX_DELAY);
}
void scroll(){
  if(panel::current.mode!=panel::Stocks){
    if(buses::active())buses::show();
    else if(weather::active())weather::show();
    else panel::begin();
    return;
  }
  if(!*cfg.ssid || !online() || !uint32_t(WiFi.localIP()) || !count || !synced()){
    snprintf(banner,sizeof banner,"%s",*cfg.ssid?status():"USB SETUP");
  }
  else if(screen.mode){
    // Freeze one quote across the three panels, even during a refresh.
    if(phase==0)snapshot=quotes[slide];
    const Quote &q=snapshot;
    bool falling=phase==2 && q.change<0;
    if(phase==0)snprintf(banner,sizeof banner,"%s",q.symbol);
    else if(q.error)snprintf(banner,sizeof banner,"%s",q.error);
    else if(phase==1){
      snprintf(banner,sizeof banner,"$%.2f",q.price);
      if(matrix.getTextColumns(banner)>32)snprintf(banner,sizeof banner,"%.2f",q.price);
    }else snprintf(banner,sizeof banner,"%c%.2f%%",q.change>0?'^':q.change<0?'~':'=',fabs(q.change));
    uint16_t hold=(phase==1?2400:1850)+(5-int(screen.speed))*160;
    if(++phase>2 || (phase==2 && (q.error||!isfinite(q.change)))){
      phase=0;slide=(slide+1)%count;
    }
    if(matrix.getTextColumns(banner)<=32){
      auto direction=falling?PA_SCROLL_DOWN:PA_SCROLL_UP;
      matrix.displayText(banner,PA_CENTER,stepMs()/2,hold,direction,direction);
      return;
    }
  }
  else{
    Quote &q=quotes[slide];slide=(slide+1)%count;
    if(q.error)snprintf(banner,sizeof banner,"%s %s",q.symbol,q.error);
    else if(isfinite(q.change))snprintf(banner,sizeof banner,"%s $%.2f %c%.2f%%",q.symbol,q.price,q.change>0?'^':q.change<0?'~':'=',fabs(q.change));
    else snprintf(banner,sizeof banner,"%s $%.2f",q.symbol,q.price);
  }
  matrix.displayScroll(banner,PA_LEFT,PA_SCROLL_LEFT,stepMs());
}
void setup(){
  Serial.begin(115200);
  Serial.setDebugOutput(false);
  neopixelWrite(8,0,0,0);
  matrix.begin();matrix.setIntensity(0);matrix.displayClear();
  matrix.displayShutdown(true);
  delay(1000);
  prefs.begin("tape",false);
  if(prefs.isKey("config") && prefs.getBytesLength("config")==sizeof cfg)prefs.getBytes("config",&cfg,sizeof cfg);
  draft=cfg;parseList(cfg.list,true);loadFeatures();
  panel::load();apps::load();
  bootId=esp_random();
  Serial.println("Starting WiFi");
  WiFi.persistent(false);
  // USB-powered display. Arduino reapplies this setting on STA_START.
  WiFi.setSleep(false);
  WiFi.onEvent([](WiFiEvent_t event,WiFiEventInfo_t info){
    if(event==ARDUINO_EVENT_WIFI_STA_DISCONNECTED)
      Serial.printf("Station disconnect reason %u\n",info.wifi_sta_disconnected.reason);
    if(event==ARDUINO_EVENT_WIFI_STA_GOT_IP)
      Serial.printf("Station IP %s\n",WiFi.localIP().toString().c_str());
  });
  if(!WiFi.mode(*cfg.ssid?WIFI_AP_STA:WIFI_AP))Serial.println("WiFi mode failed");
  Serial.println("Preparing setup network");

  String secret=prefs.getString("ap","");
  if(!secret.length()){
    char buf[17];snprintf(buf,sizeof buf,"%08lx%08lx",(unsigned long)esp_random(),(unsigned long)esp_random());
    secret=buf;prefs.putString("ap",secret);
  }
  if(prefs.isKey("screen") && prefs.getBytesLength("screen")==sizeof screen)prefs.getBytes("screen",&screen,sizeof screen);
  if(!valid(screen))screen=Screen{};
  for(int i=0;i<10;i++)matrix.addChar('0'+i,numbers[i]);
  matrix.addChar('.',point);
  matrix.addChar(1,buses::icon);
  matrix.addChar(2,buses::shortA);matrix.addChar(3,buses::shortR);
  static const uint8_t up[]={5,4,2,127,2,4},down[]={5,16,32,127,32,16};
  matrix.addChar('^',up);matrix.addChar('~',down);
  matrix.setIntensity(screen.brightness-1);
  matrix.displayShutdown(!displayEnabled);
  Serial.println("Starting setup network");
  if(!WiFi.softAP("Tape-C3",secret.c_str()))Serial.println("AP failed");
  narrowChannel(WIFI_IF_AP);
  WiFi.setAutoReconnect(true);
  if(*cfg.ssid)joinStation(cfg.ssid,cfg.pass);
  if(*cfg.ssid)configTime(0,0,"pool.ntp.org","time.google.com");
  const char* headers[]={"X-Tape","Accept-Encoding"};server.collectHeaders(headers,2);
  server.on("/",HTTP_GET,[]{dashboard::asset(server,"text/html; charset=utf-8",page,htmlGz,sizeof htmlGz);});
  server.on("/studio.js",HTTP_GET,[]{dashboard::asset(server,"application/javascript; charset=utf-8",studioScript,studioGz,sizeof studioGz);});
  server.on("/frames",HTTP_GET,mirror::open);
  // Independent of the two streaming slots. Reply owns the encoded bytes.
  server.on("/frame",HTTP_GET,[]{
    auto *reply=dashboard::acquire(server,mirror::PayloadSize);
    if(!reply)return;
    char data[mirror::PayloadSize+1];
    mirror::encode(data);
    data[mirror::PayloadSize]=0;
    reply->json=data;
    reply->begin("text/plain",nullptr,reply->json.length(),false);
  });
  server.on("/content",HTTP_GET,[]{
    auto *reply=dashboard::acquire(server,3000+2*(panel::current.bytes+panel::current.columns));
    if(reply){panel::encodeContent(reply->json);reply->finishJSON();}
  });
  server.on("/content",HTTP_POST,panel::saveContent);
  server.on("/timer",HTTP_POST,apps::timerPost);
  server.on("/power",HTTP_POST,apps::powerPost);
  server.on("/schedule",HTTP_POST,apps::schedulePost);
  server.on("/restart",HTTP_POST,restartDevice);
  server.on("/night",HTTP_POST,nightPost);
  server.on("/update",HTTP_POST,updater::finish,updater::receive);
  server.on("/display",HTTP_POST,displaySettings);
  server.on("/state",HTTP_GET,state);server.on("/save",HTTP_POST,save);server.begin();
  Serial.printf("HTTP listening on port %u\n",port);
  jobs=xQueueCreate(1,sizeof(Job));results=xQueueCreate(1,sizeof(Result));
  xTaskCreate(fetchTask,"feeds",10240,nullptr,1,nullptr);
  startup.started=millis();
  if(!*cfg.ssid)Serial.println("USB SETUP READY");
  console::help();
}
void loop(){
  console::tick();
  if(reconnectGate.due(millis(),!testingWifi && *cfg.ssid && !online()))WiFi.reconnect();
  mirror::tick();
  dashboard::tick();
  server.handleClient();
  if(updater::reboot && int32_t(millis()-updater::reboot)>=0)ESP.restart();
  apps::tick();schedule();nightTick();
  if(sleeping){
    if(showingAddress){showingAddress=false;startup.last=0;}
    delay(2);return;
  }
  // Keep the console, web server, timers and network responsive during DHCP.
  const bool connected=online();
  const uint32_t station=connected?uint32_t(WiFi.localIP()):0;
  const auto action=startup.poll(millis(),*cfg.ssid,testingWifi,connected,station,restartScreen);
  if(action==StartupDisplay::Wait){delay(2);return;}
  if(restartScreen || action!=StartupDisplay::Continue){
    if(buses::active())buses::resetRotation();
    restartScreen=false;panel::playing=false;phase=0;matrix.displayClear();
    showingAddress=action==StartupDisplay::Announce;
    if(showingAddress){
      snprintf(addressBanner,sizeof addressBanner,"%s:%u",IPAddress(station).toString().c_str(),unsigned(port));
      if(console::stage==console::Idle)Serial.printf("Display: %s\n",addressBanner);
      matrix.displayScroll(addressBanner,PA_LEFT,PA_SCROLL_LEFT,stepMs());
    }else scroll();
  }
  if(panel::playing && apps::isTimer())apps::draw();
  else if(panel::playing)panel::animate();
  else if(matrix.displayAnimate()){
    if(showingAddress){
      // Only report an address after the matrix finishes the entire scroll.
      memcpy(lastAddress,addressBanner,sizeof lastAddress);
      showingAddress=false;
    }
    scroll();
  }
  delay(2);
}
