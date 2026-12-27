#pragma once
struct Night { uint16_t start=0,end=420; uint8_t mode=0; } night;
bool sleeping=false,dimmed=false,displayEnabled=true;
void loadFeatures(){
  displayEnabled=prefs.getBool("displayOn",true);
  if(prefs.isKey("night") && prefs.getBytesLength("night")==sizeof night)prefs.getBytes("night",&night,sizeof night);
}
void nightPost(){
  if(!localWrite())return server.send(403);
  Night n;
  for(const char *k:{"start","end","mode"}){
    String v=server.arg(k);
    if(v!=String(v.toInt())||v.toInt()<0||v.toInt()>(strcmp(k,"mode")?1439:2))return server.send(400);
  }
  n.start=server.arg("start").toInt();n.end=server.arg("end").toInt();n.mode=server.arg("mode").toInt();
  if(n.mode && n.start==n.end)return server.send(400,"text/plain","Choose different start and end times.");
  if(prefs.putBytes("night",&n,sizeof n)!=sizeof n)return server.send(500,"text/plain","Could not save schedule.");
  night=n;server.send(200,"text/plain","Schedule saved.");
}
void nightTick(){
  int m=(time(nullptr)/60+480)%1440; // Singapore UTC+8
  bool active=synced() && (night.start<night.end?(m>=night.start&&m<night.end):(m>=night.start||m<night.end));
  bool off=!displayEnabled||(active&&night.mode==2),dim=active&&night.mode==1;
  if(off!=sleeping || dim!=dimmed || restartScreen){
    // A clock sync can change dimming halfway through the boot address.
    restartScreen=!off && (sleeping || restartScreen);
    sleeping=off;dimmed=dim;
    matrix.setIntensity(dim?0:screen.brightness-1);
    matrix.displayShutdown(off);
  }
}
void extraState(String &s){
  s+=",\"night\":[";s+=night.start;s+=',';s+=night.end;s+=',';s+=int(night.mode);s+=',';
  s+=sleeping?2:dimmed?1:0;
  s+="],\"slot\":\"";s+=esp_ota_get_running_partition()->label;s+="\"";
}
