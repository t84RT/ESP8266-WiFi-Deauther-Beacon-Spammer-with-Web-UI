/*
 * ESP8266 Deauther + 广告机 + Web管理
 * 基于SpacehuhnTech esp8266_deauther v2 参考实现
 * 
 * 功能:
 * 1. AP和设备扫描 (支持Deauth辅助扫描)
 * 2. Deauth攻击 (802.11去认证帧)
 * 3. Beacon广告机 (虚拟WiFi热点广播)
 * 4. 现代化Web管理界面
 * 
 * 作者: 小吴同学电气设计
 * 平台: VSCode + PlatformIO + ESP8266 (NodeMCU v2)
 */

#include "config.h"
#include "wifi_scanner.h"
#include "deauth_attack.h"
#include "beacon_spam.h"
#include "web_server.h"

void setup() {
    // 初始化串口
    Serial.begin(115200);
    Serial.println("\n========================================");
    Serial.println("  ESP8266 Deauther + 广告机");
    Serial.println("  小吴同学电气设计");
    Serial.println("========================================");
    
    // 设置随机种子
    randomSeed(os_random());
    
    // 初始化WiFi模式 (AP + STA)
    WiFi.mode(WIFI_AP_STA);
    WiFi.disconnect();
    
    // 启动AP模式
    Serial.printf("启动AP: %s (信道 %d)...\n", AP_SSID, AP_CHANNEL);
    WiFi.softAP(AP_SSID, AP_PASSWORD, AP_CHANNEL, 0, 4);
    
    Serial.printf("AP IP地址: %s\n", WiFi.softAPIP().toString().c_str());
    Serial.printf("默认密码: %s\n", AP_PASSWORD);
    
    // 初始化各个模块
    initScanner();
    initDeauth();
    initBeaconSpam();
    initWebServer();
    
    Serial.println("========================================");
    Serial.println("系统初始化完成!");
    Serial.println("请连接WiFi后访问 http://192.168.4.1");
    Serial.println("========================================\n");
}

void loop() {
    // Deauth攻击循环
    deauthLoop();
    
    // Beacon广告机循环
    beaconLoop();
    
    // 其他任务...
    delay(1);
}
