/*
 * 配置和工具函数实现
 */

#include "config.h"

// ==================== 全局变量定义 ====================
AP_Info ap_list[MAX_AP_COUNT];
STA_Info sta_list[MAX_STA_COUNT];
Beacon_SSID beacon_ssids[MAX_BEACON_SSIDS];
Deauth_Target deauth_targets[MAX_DEAUTH_TARGETS];

uint16_t ap_count = 0;
uint16_t sta_count = 0;
uint16_t beacon_count = 0;
uint16_t deauth_target_count = 0;

bool deauth_running = false;
bool beacon_running = false;
bool scan_running = false;

uint8_t current_channel = 1;

// ==================== 工具函数实现 ====================

String macToString(const uint8_t* mac) {
    char buf[18];
    snprintf(buf, sizeof(buf), "%02X:%02X:%02X:%02X:%02X:%02X",
             mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return String(buf);
}

void stringToMac(const String& macStr, uint8_t* mac) {
    int i = 0;
    const char* str = macStr.c_str();
    while (*str && i < 6) {
        mac[i++] = (uint8_t)strtol(str, NULL, 16);
        str = strchr(str, ':');
        if (!str) break;
        str++;
    }
}

String getEncryptionTypeName(uint8_t auth) {
    switch (auth) {
        case ENC_TYPE_NONE: return "Open";
        case ENC_TYPE_WEP: return "WEP";
        case ENC_TYPE_TKIP: return "WPA TKIP";
        case ENC_TYPE_CCMP: return "WPA2 CCMP";
        case ENC_TYPE_AUTO: return "WPA/WPA2 Auto";
        default: return "Unknown";
    }
}

String getVendorFromMAC(const uint8_t* mac) {
    // 简化的厂商识别
    uint32_t oui = (mac[0] << 16) | (mac[1] << 8) | mac[2];
    
    switch (oui) {
        case 0x001A2B: return "Apple";
        case 0x001E52: return "Apple";
        case 0x002500: return "Apple";
        case 0x002608: return "Apple";
        case 0x0026B0: return "Apple";
        case 0x001D4F: return "Intel";
        case 0x001E65: return "Intel";
        case 0x00155D: return "Microsoft";
        case 0x005056: return "VMware";
        case 0x000C29: return "VMware";
        case 0x001C14: return "Cisco";
        case 0x001A6B: return "Cisco";
        case 0x002401: return "Cisco";
        case 0x00265A: return "Samsung";
        case 0x001599: return "Samsung";
        case 0x342387: return "Xiaomi";
        case 0x640980: return "Xiaomi";
        case 0xACCF23: return "Huawei";
        case 0x00E0FC: return "TP-Link";
        case 0x5C63BF: return "TP-Link";
        case 0x8CAE4C: return "TP-Link";
        case 0x00904C: return "Netgear";
        case 0x20AA4B: return "Google";
        default: return "Unknown";
    }
}
