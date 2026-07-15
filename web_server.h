/*
 * Web管理界面模块
 * 实现Web服务器和API接口
 */

#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include "config.h"
#include <ESPAsyncWebServer.h>

// 初始化Web服务器
void initWebServer();

// 注册所有API路由
void registerAPIRoutes(AsyncWebServer* server);

// 注册静态页面路由
void registerStaticRoutes(AsyncWebServer* server);

// Web主页HTML
const char* getIndexHTML();

// API: 获取AP列表
void handleGetAPList(AsyncWebServerRequest* request);

// API: 获取站点列表
void handleGetSTAList(AsyncWebServerRequest* request);

// API: 开始扫描
void handleStartScan(AsyncWebServerRequest* request);

// API: 停止扫描
void handleStopScan(AsyncWebServerRequest* request);

// API: 添加Deauth目标
void handleAddDeauthTarget(AsyncWebServerRequest* request);

// API: 移除Deauth目标
void handleRemoveDeauthTarget(AsyncWebServerRequest* request);

// API: 获取Deauth目标列表
void handleGetDeauthTargets(AsyncWebServerRequest* request);

// API: 开始Deauth攻击
void handleStartDeauth(AsyncWebServerRequest* request);

// API: 停止Deauth攻击
void handleStopDeauth(AsyncWebServerRequest* request);

// API: 添加Beacon SSID
void handleAddBeaconSSID(AsyncWebServerRequest* request);

// API: 移除Beacon SSID
void handleRemoveBeaconSSID(AsyncWebServerRequest* request);

// API: 获取Beacon SSID列表
void handleGetBeaconSSIDs(AsyncWebServerRequest* request);

// API: 开始Beacon广播
void handleStartBeacon(AsyncWebServerRequest* request);

// API: 停止Beacon广播
void handleStopBeacon(AsyncWebServerRequest* request);

// API: 获取系统状态
void handleGetStatus(AsyncWebServerRequest* request);

// API: 清除所有数据
void handleClearAll(AsyncWebServerRequest* request);

#endif // WEB_SERVER_H
