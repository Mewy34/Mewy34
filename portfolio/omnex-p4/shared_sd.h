#pragma once
#include <Arduino.h>
#include <FS.h>
#include <vfs_api.h>
#include <esp_vfs_fat.h>
#include <sdmmc_cmd.h>
#include <driver/sdmmc_host.h>
#include <freertos/semphr.h>

// Both file interfaces use one native mount. Board startup already owns LDO4.
// The generic Arduino P4 SD power pin is GPIO45, which is touch SDA here.
inline sdmmc_card_t *omnexSharedCard=nullptr;
inline SemaphoreHandle_t sharedSdMutex(){static SemaphoreHandle_t value=xSemaphoreCreateRecursiveMutex();return value;}
struct SharedSdGuard {
    bool locked=false;
    SharedSdGuard(){auto mutex=sharedSdMutex();locked=mutex&&xSemaphoreTakeRecursive(mutex,portMAX_DELAY)==pdTRUE;}
    ~SharedSdGuard(){if(locked)xSemaphoreGiveRecursive(sharedSdMutex());}
};
inline esp_err_t sharedSdMount(bool allowFormat=false){
    SharedSdGuard guard;if(!guard.locked)return ESP_ERR_NO_MEM;
    if(omnexSharedCard)return ESP_OK;
    sdmmc_host_t host=SDMMC_HOST_DEFAULT();
    host.slot=SDMMC_HOST_SLOT_0;host.max_freq_khz=10000;
    host.flags=SDMMC_HOST_FLAG_1BIT|SDMMC_HOST_FLAG_DEINIT_ARG;
    host.deinit_p=sdmmc_host_deinit_slot;
    sdmmc_slot_config_t slot={};
    slot.cd=SDMMC_SLOT_NO_CD;slot.wp=SDMMC_SLOT_NO_WP;slot.width=1;
    slot.flags=SDMMC_SLOT_FLAG_INTERNAL_PULLUP;
    esp_vfs_fat_sdmmc_mount_config_t config={};
    config.format_if_mount_failed=allowFormat;config.max_files=6;
    config.allocation_unit_size=16*1024;config.disk_status_check_enable=true;
    esp_err_t err=esp_vfs_fat_sdmmc_mount("/sdcard",&host,&slot,&config,&omnexSharedCard);
    if(err!=ESP_OK)omnexSharedCard=nullptr;
    return err;
}
inline esp_err_t sharedSdUnmount(){
    SharedSdGuard guard;if(!guard.locked)return ESP_ERR_NO_MEM;
    if(!omnexSharedCard)return ESP_OK;
    esp_err_t err=esp_vfs_fat_sdcard_unmount("/sdcard",omnexSharedCard);
    if(err==ESP_OK)omnexSharedCard=nullptr;
    return err;
}
class SharedSdFS:public fs::FS {
public:
    SharedSdFS():fs::FS(fs::FSImplPtr(new VFSImpl())){_impl->mountpoint("/sdcard");}
    uint64_t totalBytes() const{uint64_t total=0,free=0;SharedSdGuard guard;if(guard.locked&&omnexSharedCard)esp_vfs_fat_info("/sdcard",&total,&free);return total;}
    uint64_t usedBytes() const{uint64_t total=0,free=0;SharedSdGuard guard;if(guard.locked&&omnexSharedCard)esp_vfs_fat_info("/sdcard",&total,&free);return total>=free?total-free:0;}
};
