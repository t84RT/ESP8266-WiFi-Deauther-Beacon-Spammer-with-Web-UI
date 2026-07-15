/*
 * WiFi扫描模块实现
 */

#include "wifi_scanner.h"
#include <user_interface.h>

extern "C" {
    #include <wifi_ll.h>
}

void initScanner() {
    clearAPList();
    clearSTAList();
    WiFi.mode(WIFI_STA);
    wifi_set_opmode(STATION_MODE);
}

void startAPScan() {
    if (scan_running) return;
    
    scan_running = true;
    clearAPList();
    
    Serial.println("开始AP扫描...");
    
    // 设置扫描参数
    struct scan_config config;
    config.ssid = 0;
    config.bssid = 0;
    config.channel = 0;  // 0 = 所有信道
    config.show_hidden = 1;
    
    wifi_station_scan(&config, [](void* arg, STATUS status) {
        if (status == OK) {
            processAPScanResults();
        }
        scan_running = false;
        Serial.println("AP扫描完成");
    }, NULL);
}

void processAPScanResults() {
    struct bss_info* bss = wifi_station_get_scan_result();
    ap_count = 0;
    
    while (bss && ap_count < MAX_AP_COUNT) {
        // 检查是否已存在
        bool exists = false;
        for (int i = 0; i < ap_count; i++) {
            if (memcmp(ap_list[i].bssid, bss->bssid, 6) == 0) {
                exists = true;
                break;
            }
        }
        
        if (!exists) {
            ap_list[ap_count].ssid = String((const char*)bss->ssid);
            memcpy(ap_list[ap_count].bssid, bss->bssid, 6);
            ap_list[ap_count].rssi = bss->rssi;
            ap_list[ap_count].channel = bss->channel;
            ap_list[ap_count].encryption = bss->authmode;
            ap_list[ap_count].selected = false;
            ap_count++;
        }
        
        bss = bss->next.stqe_next;
    }
    
    Serial.printf("扫描到 %d 个AP\n", ap_count);
}

void startSTAScan() {
    if (scan_running) return;
    
    scan_running = true;
    clearSTAList();
    
    Serial.println("开始站点扫描...");
    
    // 启用混杂模式
    wifi_set_promiscuous_rx_cb(promiscuous_cb);
    wifi_promiscuous_enable(1);
}

void stopAllScans() {
    wifi_promiscuous_enable(0);
    scan_running = false;
}

void clearAPList() {
    ap_count = 0;
    memset(ap_list, 0, sizeof(ap_list));
}

void clearSTAList() {
    sta_count = 0;
    memset(sta_list, 0, sizeof(sta_list));
}

void setChannel(uint8_t ch) {
    if (ch < 1 || ch > 14) return;
    current_channel = ch;
    wifi_set_channel(ch);
}

int findAPByBSSID(const uint8_t* bssid) {
    for (int i = 0; i < ap_count; i++) {
        if (memcmp(ap_list[i].bssid, bssid, 6) == 0) {
            return i;
        }
    }
    return -1;
}

int findSTAByMAC(const uint8_t* mac) {
    for (int i = 0; i < sta_count; i++) {
        if (memcmp(sta_list[i].mac, mac, 6) == 0) {
            return i;
        }
    }
    return -1;
}

void promiscuous_cb(uint8_t* buf, uint16_t len) {
    if (len < 24) return;
    
    // 解析802.11帧头
    uint8_t* dst_mac = buf + 4;
    uint8_t* src_mac = buf + 10;
    uint8_t* bssid   = buf + 16;
    
    // 过滤广播和组播
    if ((src_mac[0] & 0x01) != 0) return;
    
    // 检查是否是数据帧(类型2)
    uint8_t frame_type = (buf[0] >> 2) & 0x03;
    if (frame_type != 2) return;
    
    // 查找或添加站点
    int idx = findSTAByMAC(src_mac);
    if (idx < 0 && sta_count < MAX_STA_COUNT) {
        memcpy(sta_list[sta_count].mac, src_mac, 6);
        memcpy(sta_list[sta_count].bssid, bssid, 6);
        sta_list[sta_count].rssi = 0;  // TODO: 获取RSSI
        sta_list[sta_count].vendor = getVendorFromMAC(src_mac);
        sta_list[sta_count].selected = false;
        idx = sta_count++;
    }
}
