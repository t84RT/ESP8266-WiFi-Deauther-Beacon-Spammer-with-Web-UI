/*
 * Beacon广告机模块实现
 */

#include "beacon_spam.h"
#include <user_interface.h>

extern "C" {
    #include <wifi_ll.h>
}

static unsigned long last_beacon_time = 0;
static uint16_t current_beacon_index = 0;

void initBeaconSpam() {
    clearBeaconSSIDs();
    beacon_running = false;
    loadDefaultBeaconSSIDs();
}

void generateRandomBSSID(uint8_t* bssid) {
    for (int i = 0; i < 6; i++) {
        bssid[i] = random(0, 256);
    }
    // 设置为本地管理地址
    bssid[0] |= 0x02;
    bssid[0] &= ~0x01;
}

bool sendBeaconFrame(const String& ssid, uint8_t channel, const uint8_t* bssid) {
    uint8_t packet[512];
    int pos = 0;
    
    uint8_t random_bssid[6];
    if (bssid == nullptr) {
        generateRandomBSSID(random_bssid);
        bssid = random_bssid;
    }
    
    // Frame Control: Beacon (Type 0, Subtype 8)
    packet[pos++] = 0x80;  // Version 0, Type 0 (Management), Subtype 8 (Beacon)
    packet[pos++] = 0x00;
    
    // Duration
    packet[pos++] = 0x00;
    packet[pos++] = 0x00;
    
    // Destination: Broadcast
    for (int i = 0; i < 6; i++) packet[pos++] = 0xFF;
    
    // Source / BSSID
    for (int i = 0; i < 6; i++) packet[pos++] = bssid[i];
    for (int i = 0; i < 6; i++) packet[pos++] = bssid[i];
    
    // Sequence Control
    packet[pos++] = 0x00;
    packet[pos++] = 0x00;
    
    // Timestamp
    for (int i = 0; i < 8; i++) packet[pos++] = 0x00;
    
    // Beacon Interval (100 TU = 102.4ms)
    packet[pos++] = 0x64;
    packet[pos++] = 0x00;
    
    // Capability Info: ESS + Privacy
    packet[pos++] = 0x31;
    packet[pos++] = 0x00;
    
    // SSID Tag
    packet[pos++] = 0x00;  // Tag ID: SSID
    int ssid_len = ssid.length();
    if (ssid_len > 32) ssid_len = 32;
    packet[pos++] = ssid_len;
    for (int i = 0; i < ssid_len; i++) {
        packet[pos++] = ssid[i];
    }
    
    // Supported Rates
    packet[pos++] = 0x01;  // Tag ID: Supported Rates
    packet[pos++] = 0x08;  // Length
    packet[pos++] = 0x82;  // 1Mbps (B)
    packet[pos++] = 0x84;  // 2Mbps (B)
    packet[pos++] = 0x8B;  // 5.5Mbps (B)
    packet[pos++] = 0x96;  // 11Mbps (B)
    packet[pos++] = 0x0C;  // 6Mbps
    packet[pos++] = 0x12;  // 9Mbps
    packet[pos++] = 0x18;  // 12Mbps
    packet[pos++] = 0x24;  // 18Mbps
    
    // DS Parameter Set (Channel)
    packet[pos++] = 0x03;  // Tag ID: DS Parameter
    packet[pos++] = 0x01;
    packet[pos++] = channel;
    
    // Send packet
    setChannel(channel);
    int ret = wifi_send_pkt_freedom(packet, pos, 0);
    
    return ret == 0;
}

bool addBeaconSSID(const String& ssid) {
    if (beacon_count >= MAX_BEACON_SSIDS) {
        return false;
    }
    
    // 检查是否已存在
    for (int i = 0; i < beacon_count; i++) {
        if (beacon_ssids[i].ssid == ssid) {
            return true;  // 已存在
        }
    }
    
    beacon_ssids[beacon_count].ssid = ssid;
    beacon_ssids[beacon_count].enabled = true;
    beacon_count++;
    
    Serial.printf("添加Beacon SSID: [%s]\n", ssid.c_str());
    
    return true;
}

bool removeBeaconSSID(uint16_t index) {
    if (index >= beacon_count) {
        return false;
    }
    
    for (int i = index; i < beacon_count - 1; i++) {
        beacon_ssids[i] = beacon_ssids[i + 1];
    }
    
    beacon_count--;
    return true;
}

void clearBeaconSSIDs() {
    beacon_count = 0;
    memset(beacon_ssids, 0, sizeof(beacon_ssids));
}

void loadDefaultBeaconSSIDs() {
    // 默认广告SSID列表
    const char* default_ssids[] = {
        "📢 免费WiFi已覆盖",
        "🎁 扫码领优惠券",
        "🎉 今日特价活动",
        "💝 会员专享网络",
        "🌟 本店WiFi热点",
        "📱 欢迎连接WiFi",
        "🎊 新店开业优惠",
        "🔥 限时免费上网",
        "💎 VIP客户网络",
        "🎯 点击获取密码",
        "✨ 智能WiFi服务",
        "🎈 欢迎光临本店",
        "📡 公共WiFi热点",
        "🎪 商场免费网络",
        "🎠 儿童区WiFi",
        "🎵 音乐餐厅WiFi",
        "☕ 咖啡厅免费网",
        "🍔 快餐店WiFi",
        "🏪 便利店WiFi",
        "🏨 酒店客房WiFi"
    };
    
    int count = sizeof(default_ssids) / sizeof(default_ssids[0]);
    for (int i = 0; i < count && i < MAX_BEACON_SSIDS; i++) {
        addBeaconSSID(String(default_ssids[i]));
    }
}

void startBeaconSpam() {
    if (beacon_count == 0) {
        Serial.println("没有Beacon SSID");
        return;
    }
    
    beacon_running = true;
    last_beacon_time = 0;
    current_beacon_index = 0;
    
    Serial.printf("开始Beacon广播，SSID数: %d\n", beacon_count);
}

void stopBeaconSpam() {
    beacon_running = false;
    Serial.println("停止Beacon广播");
}

void beaconLoop() {
    if (!beacon_running || beacon_count == 0) {
        return;
    }
    
    unsigned long now = millis();
    if (now - last_beacon_time < BEACON_INTERVAL_MS) {
        return;
    }
    
    last_beacon_time = now;
    
    // 循环发送每个SSID
    if (beacon_ssids[current_beacon_index].enabled) {
        uint8_t channel = (current_beacon_index % 13) + 1;
        sendBeaconFrame(beacon_ssids[current_beacon_index].ssid, channel);
    }
    
    current_beacon_index++;
    if (current_beacon_index >= beacon_count) {
        current_beacon_index = 0;
    }
}
