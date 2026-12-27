#pragma once
#include <esp_ota_ops.h>
#include <mbedtls/pk.h>
#include <mbedtls/sha256.h>
#include "public.h"

// Package = SHA256(image) || RSA-2048 signature of the image || image.
namespace updater {
esp_ota_handle_t handle=0;
const esp_partition_t *target=nullptr;
mbedtls_sha256_context sha;
uint8_t digest[32];
bool allowed=false,success=false;
uint32_t reboot=0;
void cancel(){
  if(handle)esp_ota_abort(handle);
  handle=0;allowed=false;mbedtls_sha256_free(&sha);
}
bool authorized(uint8_t *data){
  mbedtls_pk_context pk;
  mbedtls_pk_init(&pk);
  bool ok=mbedtls_pk_parse_public_key(&pk,(const uint8_t*)publicKey,sizeof publicKey)==0 &&
    mbedtls_pk_verify(&pk,MBEDTLS_MD_SHA256,data,32,data+32,256)==0;
  mbedtls_pk_free(&pk);
  return ok;
}
void receive(){
  HTTPUpload &up=server.upload();
  if(up.status==UPLOAD_FILE_START){
    cancel();success=false;
    allowed=localWrite() && up.name=="firmware" && !reboot && !testingWifi;
  }else if(up.status==UPLOAD_FILE_ABORTED)cancel();
  else if(allowed && up.status==UPLOAD_FILE_WRITE){
    uint8_t *data=up.buf;
    size_t size=up.currentSize;
    if(!handle){
      if(size<=288 || data[288]!=0xe9 || !authorized(data))return cancel();
      memcpy(digest,data,32);data+=288;size-=288;
      target=esp_ota_get_next_update_partition(nullptr);
      mbedtls_sha256_init(&sha);
      if(!target || mbedtls_sha256_starts_ret(&sha,0) ||
         esp_ota_begin(target,OTA_WITH_SEQUENTIAL_WRITES,&handle)!=ESP_OK)return cancel();
    }
    if(size && (mbedtls_sha256_update_ret(&sha,data,size) || esp_ota_write(handle,data,size)!=ESP_OK))cancel();
  }else if(allowed && up.status==UPLOAD_FILE_END && handle){
    uint8_t actual[32];
    if(mbedtls_sha256_finish_ret(&sha,actual) || memcmp(actual,digest,32))return cancel();
    const auto err=esp_ota_end(handle);
    handle=0;
    success=err==ESP_OK && esp_ota_set_boot_partition(target)==ESP_OK;
    cancel();
  }
}
void finish(){
  if(!success){cancel();server.send(403,"text/plain","Update rejected. Choose a signed firmware update for this display.");return;}
  success=false;server.send(200,"text/plain","Verified. Restarting the device…");
  reboot=millis()+1200;
}
}
