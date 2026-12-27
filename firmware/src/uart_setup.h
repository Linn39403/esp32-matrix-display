#pragma once

// USB bridge to UART0, 115200 8N1. The display and HTTP server keep running
// while the operator types. No input is echoed or logged by the firmware.
namespace console {
enum Stage { Idle, Network, Password, Confirm, Disconnecting, Connecting };
Stage stage=Idle;
char line[112]={}, name[sizeof cfg.ssid]={}, key[sizeof cfg.pass]={};
size_t used=0;
uint32_t since=0;
bool invalid=false,afterCR=false;

void wipe(char *buf,size_t size){
  volatile char *p=buf;
  while(size--)*p++=0;
}
void clearLine(){
  wipe(line,sizeof line);used=0;invalid=false;
}
void clear(){
  clearLine();wipe(name,sizeof name);wipe(key,sizeof key);stage=Idle;
}
void help(){
  Serial.println("WIFI = set 2.4 GHz Wi-Fi | STATUS = address | AP = setup network key | HELP");
  Serial.println("Send each line with Enter. Turn local echo off. Ctrl+C cancels.");
}
void cancel(const char *reason){
  bool restore=testingWifi;
  testingWifi=false;
  clear();
  Serial.println(reason);
  if(restore){
    WiFi.disconnect(false,false);
    WiFi.setAutoReconnect(true);
    if(*cfg.ssid)joinStation(cfg.ssid,cfg.pass);
    else WiFi.mode(WIFI_AP);
  }
}
void trial(){
  if(updater::reboot||updater::allowed||updater::handle)
    return cancel("Device busy. Try WIFI later.");
  testingWifi=true;
  Serial.println("Testing Wi-Fi for up to 30 seconds...");
  WiFi.setAutoReconnect(false);
  if(!WiFi.mode(WIFI_AP_STA))return cancel("Wi-Fi unavailable. Settings unchanged.");
  WiFi.disconnect(false,false);
  stage=Disconnecting;since=millis();
}
void advance(){
  if(invalid)return cancel("Invalid or oversized input. Settings unchanged. Type WIFI to retry.");
  if(testingWifi){
    if(!strcmp(line,"CANCEL"))cancel("Cancelled. Settings unchanged.");
    return;
  }
  if(stage==Network){
    if(!used||used>=sizeof name)return cancel("SSID must be 1-32 bytes. Type WIFI to retry.");
    strcpy(name,line);stage=Password;
    Serial.println("Password (8-63 bytes, echo off):");
  }else if(stage==Password){
    if(used<8||used>=sizeof key)return cancel("Password must be 8-63 bytes. Type WIFI to retry.");
    strcpy(key,line);stage=Confirm;
    Serial.println("Type SAVE to test and store, or CANCEL to keep settings.");
  }else if(stage==Confirm){
    if(!strcmp(line,"SAVE"))trial();
    else cancel("Cancelled. Settings unchanged.");
  }else if(!strcmp(line,"WIFI")){
    stage=Network;
    Serial.println("SSID (1-32 bytes):");
  }else if(!strncmp(line,"WIFI ",5)){
    // Compatibility with the original USB provisioning utility.
    char *sep=strchr(line+5,'\t');
    if(!sep || sep==line+5 || size_t(sep-line-5)>=sizeof name ||
       strlen(sep+1)<8 || strlen(sep+1)>=sizeof key || strchr(sep+1,'\t'))
      return cancel("Invalid Wi-Fi input. Type WIFI to retry.");
    *sep=0;strcpy(name,line+5);strcpy(key,sep+1);trial();
  }else if(!strcmp(line,"STATUS")){
    if(online())Serial.printf("Connected http://%s:%u/\n",WiFi.localIP().toString().c_str(),port);
    else Serial.println(*cfg.ssid?"Offline. Type WIFI to change network.":"Not configured. Type WIFI.");
  }else if(!strcmp(line,"AP")){
    Serial.printf("Tape-C3 setup key: %s  http://192.168.4.1/\n",prefs.getString("ap","").c_str());
  }else if(used)help();
}
void tick(){
  if(!testingWifi && (stage!=Idle||used||invalid) && millis()-since>=90000)
    cancel("Timed out. Settings unchanged.");
  for(int i=0;i<128 && Serial.available();i++){
    int c=Serial.read();
    if(c<0)break;
    if(c=='\n' && afterCR){afterCR=false;continue;}
    afterCR=c=='\r';
    if(!testingWifi)since=millis();
    if(c==3){cancel("Cancelled. Settings unchanged.");continue;}
    if(c=='\n'||c=='\r'){advance();clearLine();continue;}
    if(c==8||c==127){if(used)line[--used]=0;continue;}
    if((c<32 && !(c=='\t' && stage==Idle && !strncmp(line,"WIFI ",5))) || used>=sizeof line-1)
      invalid=true;
    else line[used++]=char(c);
  }
  if(!testingWifi)return;
  if(millis()-since>=30000)return cancel("Wi-Fi failed. Settings unchanged. Type WIFI to retry.");
  // Require the old association to end before accepting an address.
  if(stage==Disconnecting && !online() && millis()-since>=300){
    joinStation(name,key);stage=Connecting;
  }else if(stage==Connecting && online() && uint32_t(WiFi.localIP()) && WiFi.SSID()==name){
    draft=cfg;
    memcpy(draft.ssid,name,sizeof name);memcpy(draft.pass,key,sizeof key);
    if(memcmp(&cfg,&draft,sizeof cfg) && prefs.putBytes("config",&draft,sizeof draft)!=sizeof draft){
      draft=cfg;return cancel("Storage error. Settings unchanged.");
    }
    cfg=draft;
    clear();testingWifi=false;WiFi.setAutoReconnect(true);
    configTime(0,0,"pool.ntp.org","time.google.com");
    due=millis();restartScreen=true;
    Serial.printf("USB settings saved. http://%s:%u/\n",WiFi.localIP().toString().c_str(),port);
  }
}
}
