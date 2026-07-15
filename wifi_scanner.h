/*
 * WiFi扫描模块
 * 实现AP扫描和站点(STA)扫描
 */

#ifndef WIFI_SCANNER_H
#define WIFI_SCANNER_H

#include "config.h"

// 初始化扫描模块
void initScanner();

// 开始AP扫描
void startAPScan();

// 完成AP扫描处理
void processAPScanResults();

// 开始站点扫描(混杂模式)
void startSTAScan();

// 停止所有扫描
void stopAllScans();

// 清除AP列表
void clearAPList();

// 清除站点列表
void clearSTAList();

// 切换信道
void setChannel(uint8_t ch);

// 查找AP索引
int findAPByBSSID(const uint8_t* bssid);

// 查找站点索引
int findSTAByMAC(const uint8_t* mac);

// 混杂模式回调
void promiscuous_cb(uint8_t* buf, uint16_t len);

#endif // WIFI_SCANNER_H
