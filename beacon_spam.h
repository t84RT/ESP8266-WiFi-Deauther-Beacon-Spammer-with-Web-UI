/*
 * Beacon广告机模块
 * 实现Beacon帧广播，模拟大量WiFi热点
 */

#ifndef BEACON_SPAM_H
#define BEACON_SPAM_H

#include "config.h"

// Beacon帧头部结构
typedef struct {
    uint16_t frame_control;
    uint16_t duration;
    uint8_t  destination[6];
    uint8_t  source[6];
    uint8_t  bssid[6];
    uint16_t seq_ctrl;
    uint64_t timestamp;
    uint16_t beacon_interval;
    uint16_t capability_info;
} __attribute__((packed)) beacon_frame_header_t;

// 初始化Beacon模块
void initBeaconSpam();

// 开始Beacon广播
void startBeaconSpam();

// 停止Beacon广播
void stopBeaconSpam();

// 添加Beacon SSID
bool addBeaconSSID(const String& ssid);

// 移除Beacon SSID
bool removeBeaconSSID(uint16_t index);

// 清除所有Beacon SSID
void clearBeaconSSIDs();

// 加载默认广告SSID列表
void loadDefaultBeaconSSIDs();

// Beacon广播主循环(需在loop中调用)
void beaconLoop();

// 发送单个Beacon帧
bool sendBeaconFrame(const String& ssid, uint8_t channel, const uint8_t* bssid = nullptr);

// 生成随机BSSID
void generateRandomBSSID(uint8_t* bssid);

#endif // BEACON_SPAM_H
