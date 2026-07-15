/*
 * Deauth攻击模块
 * 实现802.11去认证帧发送
 */

#ifndef DEAUTH_ATTACK_H
#define DEAUTH_ATTACK_H

#include "config.h"

// 802.11管理帧结构
typedef struct {
    uint16_t frame_control;
    uint16_t duration;
    uint8_t  destination[6];
    uint8_t  source[6];
    uint8_t  bssid[6];
    uint16_t seq_ctrl;
    uint16_t reason_code;
} __attribute__((packed)) deauth_frame_t;

// 初始化Deauth模块
void initDeauth();

// 开始Deauth攻击
void startDeauthAttack();

// 停止Deauth攻击
void stopDeauthAttack();

// 发送单个Deauth帧
bool sendDeauthFrame(const uint8_t* target, const uint8_t* bssid, bool is_broadcast = false);

// 添加Deauth目标
bool addDeauthTarget(const uint8_t* target, const uint8_t* bssid, bool is_broadcast = false);

// 移除Deauth目标
bool removeDeauthTarget(uint16_t index);

// 清除所有Deauth目标
void clearDeauthTargets();

// Deauth攻击主循环(需在loop中调用)
void deauthLoop();

// 构建Deauth帧
void buildDeauthFrame(deauth_frame_t* frame, const uint8_t* target, const uint8_t* bssid);

#endif // DEAUTH_ATTACK_H
