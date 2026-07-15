/*
 * ESP8266 Deauther + 广告机 + Web管理
 * 配置文件
 * 作者: 小吴同学电气设计
 */

#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <ESP8266WiFi.h>

// ==================== 系统配置 ====================
#define AP_SSID     "Deauther-AP"
#define AP_PASSWORD "deauther123"
#define AP_CHANNEL  6
#define WEB_PORT    80

// ==================== 功能开关 ====================
#define ENABLE_DEAUTH    true
#define ENABLE_BEACON    true
#define ENABLE_WEB       true

// ==================== 最大数量限制 ====================
#define MAX_AP_COUNT     100    // 最大扫描AP数量
#define MAX_STA_COUNT    200    // 最大扫描站点数量
#define MAX_BEACON_SSIDS 50     // 最大广告SSID数量
#define MAX_DEAUTH_TARGETS 50   // 最大Deauth目标数量

// ==================== 攻击参数 ====================
#define DEAUTH_PACKETS_PER_TARGET  20    // 每个目标每次发送的Deauth包数
#define DEAUTH_INTERVAL_MS         100   // Deauth攻击间隔(ms)
#define BEACON_INTERVAL_MS         50    // Beacon广播间隔(ms)
#define SCAN_TIME_MS               5000  // 扫描时长(ms)

// ==================== 数据结构 ====================

// AP信息结构体
typedef struct {
    String ssid;
    uint8_t bssid[6];
    int32_t rssi;
    uint8_t channel;
    uint8_t encryption;
    bool selected;
} AP_Info;

// 站点(设备)信息结构体
typedef struct {
    uint8_t mac[6];
    uint8_t bssid[6];  // 连接的AP的BSSID
    int32_t rssi;
    String vendor;
    bool selected;
} STA_Info;

// Beacon广告SSID结构体
typedef struct {
    String ssid;
    bool enabled;
} Beacon_SSID;

// Deauth目标结构体
typedef struct {
    uint8_t target[6];   // 目标MAC
    uint8_t bssid[6];    // AP的BSSID
    bool is_broadcast;   // 是否广播攻击
    bool enabled;
} Deauth_Target;

// ==================== 全局变量声明 ====================
extern AP_Info ap_list[];
extern STA_Info sta_list[];
extern Beacon_SSID beacon_ssids[];
extern Deauth_Target deauth_targets[];

extern uint16_t ap_count;
extern uint16_t sta_count;
extern uint16_t beacon_count;
extern uint16_t deauth_target_count;

extern bool deauth_running;
extern bool beacon_running;
extern bool scan_running;

extern uint8_t current_channel;

// ==================== 函数声明 ====================
String macToString(const uint8_t* mac);
void stringToMac(const String& macStr, uint8_t* mac);
String getEncryptionTypeName(uint8_t auth);
String getVendorFromMAC(const uint8_t* mac);

#endif // CONFIG_H
