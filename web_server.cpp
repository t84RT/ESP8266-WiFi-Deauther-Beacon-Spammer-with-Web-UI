/*
 * Web管理界面实现
 */

#include "web_server.h"
#include "wifi_scanner.h"
#include "deauth_attack.h"
#include "beacon_spam.h"

static AsyncWebServer* server = nullptr;

const char* getIndexHTML() {
    return R"HTML(
<!DOCTYPE html>
<html lang="zh-CN">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>ESP8266 Deauther 管理界面</title>
    <style>
        * { margin: 0; padding: 0; box-sizing: border-box; }
        body {
            font-family: 'Segoe UI', Tahoma, Geneva, Verdana, sans-serif;
            background: linear-gradient(135deg, #1a1a2e 0%, #16213e 100%);
            color: #fff;
            min-height: 100vh;
            padding: 20px;
        }
        .container { max-width: 1200px; margin: 0 auto; }
        .header {
            text-align: center;
            padding: 30px 0;
            background: rgba(255,255,255,0.05);
            border-radius: 15px;
            margin-bottom: 20px;
        }
        .header h1 {
            font-size: 2.5em;
            background: linear-gradient(45deg, #00d4ff, #7c3aed);
            -webkit-background-clip: text;
            -webkit-text-fill-color: transparent;
            margin-bottom: 10px;
        }
        .status-bar {
            display: flex;
            justify-content: center;
            gap: 30px;
            flex-wrap: wrap;
            margin-top: 15px;
        }
        .status-item {
            padding: 8px 20px;
            border-radius: 20px;
            font-size: 0.9em;
        }
        .status-active { background: #10b981; }
        .status-inactive { background: #6b7280; }
        
        .tabs {
            display: flex;
            gap: 10px;
            margin-bottom: 20px;
            flex-wrap: wrap;
        }
        .tab-btn {
            padding: 12px 24px;
            border: none;
            border-radius: 10px;
            background: rgba(255,255,255,0.1);
            color: #fff;
            cursor: pointer;
            font-size: 1em;
            transition: all 0.3s;
        }
        .tab-btn.active, .tab-btn:hover {
            background: linear-gradient(45deg, #00d4ff, #7c3aed);
            transform: translateY(-2px);
        }
        
        .tab-content { display: none; }
        .tab-content.active { display: block; }
        
        .card {
            background: rgba(255,255,255,0.05);
            border-radius: 15px;
            padding: 25px;
            margin-bottom: 20px;
        }
        .card h2 {
            margin-bottom: 20px;
            color: #00d4ff;
            font-size: 1.5em;
        }
        
        .btn {
            padding: 10px 20px;
            border: none;
            border-radius: 8px;
            cursor: pointer;
            font-size: 0.95em;
            transition: all 0.3s;
            margin: 5px;
        }
        .btn-primary { background: linear-gradient(45deg, #00d4ff, #7c3aed); color: #fff; }
        .btn-danger { background: linear-gradient(45deg, #ef4444, #dc2626); color: #fff; }
        .btn-success { background: linear-gradient(45deg, #10b981, #059669); color: #fff; }
        .btn-warning { background: linear-gradient(45deg, #f59e0b, #d97706); color: #fff; }
        .btn:hover { transform: scale(1.05); }
        .btn:disabled { opacity: 0.5; cursor: not-allowed; }
        
        .table-container { overflow-x: auto; }
        table {
            width: 100%;
            border-collapse: collapse;
            margin-top: 15px;
        }
        th, td {
            padding: 12px;
            text-align: left;
            border-bottom: 1px solid rgba(255,255,255,0.1);
        }
        th { background: rgba(0,212,255,0.2); }
        tr:hover { background: rgba(255,255,255,0.05); }
        
        .input-group {
            display: flex;
            gap: 10px;
            margin: 10px 0;
            flex-wrap: wrap;
        }
        input {
            flex: 1;
            min-width: 200px;
            padding: 10px 15px;
            border: 2px solid rgba(255,255,255,0.2);
            border-radius: 8px;
            background: rgba(255,255,255,0.05);
            color: #fff;
            font-size: 1em;
        }
        input:focus { outline: none; border-color: #00d4ff; }
        
        .badge {
            padding: 4px 10px;
            border-radius: 12px;
            font-size: 0.8em;
        }
        .badge-green { background: #10b981; }
        .badge-red { background: #ef4444; }
        .badge-blue { background: #3b82f6; }
        .badge-yellow { background: #f59e0b; }
        
        .rssi-bar {
            width: 100px;
            height: 8px;
            background: rgba(255,255,255,0.2);
            border-radius: 4px;
            overflow: hidden;
        }
        .rssi-fill {
            height: 100%;
            background: linear-gradient(90deg, #10b981, #00d4ff);
        }
        
        @media (max-width: 768px) {
            .header h1 { font-size: 1.8em; }
            .status-bar { gap: 10px; }
            .tabs { justify-content: center; }
        }
    </style>
</head>
<body>
    <div class="container">
        <div class="header">
            <h1>📡 ESP8266 Deauther</h1>
            <p>WiFi安全测试工具 | 小吴同学电气设计</p>
            <div class="status-bar">
                <div class="status-item" id="scan-status">扫描: 待机</div>
                <div class="status-item" id="deauth-status">Deauth: 待机</div>
                <div class="status-item" id="beacon-status">广告机: 待机</div>
                <div class="status-item" id="ap-count">AP: 0</div>
                <div class="status-item" id="sta-count">设备: 0</div>
            </div>
        </div>
        
        <div class="tabs">
            <button class="tab-btn active" onclick="switchTab('scan')">🔍 扫描</button>
            <button class="tab-btn" onclick="switchTab('deauth')">⚡ Deauth攻击</button>
            <button class="tab-btn" onclick="switchTab('beacon')">📢 广告机</button>
        </div>
        
        <!-- 扫描标签页 -->
        <div id="scan" class="tab-content active">
            <div class="card">
                <h2>WiFi扫描</h2>
                <div>
                    <button class="btn btn-primary" onclick="startScan()">开始AP扫描</button>
                    <button class="btn btn-warning" onclick="startSTAScan()">开始设备扫描</button>
                    <button class="btn btn-danger" onclick="stopScan()">停止扫描</button>
                    <button class="btn btn-secondary" onclick="clearAll()">清除数据</button>
                </div>
            </div>
            
            <div class="card">
                <h2>AP列表 (<span id="ap-total">0</span>)</h2>
                <div class="table-container">
                    <table id="ap-table">
                        <thead>
                            <tr>
                                <th>#</th>
                                <th>SSID</th>
                                <th>BSSID</th>
                                <th>信道</th>
                                <th>信号</th>
                                <th>加密</th>
                                <th>操作</th>
                            </tr>
                        </thead>
                        <tbody></tbody>
                    </table>
                </div>
            </div>
            
            <div class="card">
                <h2>设备列表 (<span id="sta-total">0</span>)</h2>
                <div class="table-container">
                    <table id="sta-table">
                        <thead>
                            <tr>
                                <th>#</th>
                                <th>MAC地址</th>
                                <th>厂商</th>
                                <th>连接AP</th>
                                <th>操作</th>
                            </tr>
                        </thead>
                        <tbody></tbody>
                    </table>
                </div>
            </div>
        </div>
        
        <!-- Deauth标签页 -->
        <div id="deauth" class="tab-content">
            <div class="card">
                <h2>Deauth攻击控制</h2>
                <button class="btn btn-success" onclick="startDeauth()">▶ 开始攻击</button>
                <button class="btn btn-danger" onclick="stopDeauth()">⏹ 停止攻击</button>
                <button class="btn btn-warning" onclick="clearDeauthTargets()">清空目标</button>
            </div>
            
            <div class="card">
                <h2>攻击目标列表 (<span id="deauth-total">0</span>)</h2>
                <div class="table-container">
                    <table id="deauth-table">
                        <thead>
                            <tr>
                                <th>#</th>
                                <th>目标MAC</th>
                                <th>AP BSSID</th>
                                <th>类型</th>
                                <th>操作</th>
                            </tr>
                        </thead>
                        <tbody></tbody>
                    </table>
                </div>
            </div>
        </div>
        
        <!-- 广告机标签页 -->
        <div id="beacon" class="tab-content">
            <div class="card">
                <h2>广告机控制</h2>
                <button class="btn btn-success" onclick="startBeacon()">▶ 开始广播</button>
                <button class="btn btn-danger" onclick="stopBeacon()">⏹ 停止广播</button>
                <button class="btn btn-warning" onclick="clearBeacons()">清空SSID</button>
            </div>
            
            <div class="card">
                <h2>添加SSID</h2>
                <div class="input-group">
                    <input type="text" id="new-ssid" placeholder="输入广告SSID..." maxlength="32">
                    <button class="btn btn-primary" onclick="addBeaconSSID()">添加</button>
                </div>
            </div>
            
            <div class="card">
                <h2>广告SSID列表 (<span id="beacon-total">0</span>)</h2>
                <div class="table-container">
                    <table id="beacon-table">
                        <thead>
                            <tr>
                                <th>#</th>
                                <th>SSID名称</th>
                                <th>状态</th>
                                <th>操作</th>
                            </tr>
                        </thead>
                        <tbody></tbody>
                    </table>
                </div>
            </div>
        </div>
    </div>

    <script>
        function switchTab(tabId) {
            document.querySelectorAll('.tab-content').forEach(t => t.classList.remove('active'));
            document.querySelectorAll('.tab-btn').forEach(b => b.classList.remove('active'));
            document.getElementById(tabId).classList.add('active');
            event.target.classList.add('active');
        }
        
        function updateStatus() {
            fetch('/api/status')
                .then(r => r.json())
                .then(data => {
                    document.getElementById('scan-status').className = 'status-item ' + (data.scan_running ? 'status-active' : 'status-inactive');
                    document.getElementById('scan-status').textContent = '扫描: ' + (data.scan_running ? '运行中' : '待机');
                    
                    document.getElementById('deauth-status').className = 'status-item ' + (data.deauth_running ? 'status-active' : 'status-inactive');
                    document.getElementById('deauth-status').textContent = 'Deauth: ' + (data.deauth_running ? '运行中' : '待机');
                    
                    document.getElementById('beacon-status').className = 'status-item ' + (data.beacon_running ? 'status-active' : 'status-inactive');
                    document.getElementById('beacon-status').textContent = '广告机: ' + (data.beacon_running ? '运行中' : '待机');
                    
                    document.getElementById('ap-count').textContent = 'AP: ' + data.ap_count;
                    document.getElementById('sta-count').textContent = '设备: ' + data.sta_count;
                });
        }
        
        function loadAPList() {
            fetch('/api/ap-list')
                .then(r => r.json())
                .then(data => {
                    const tbody = document.querySelector('#ap-table tbody');
                    tbody.innerHTML = '';
                    document.getElementById('ap-total').textContent = data.length;
                    
                    data.forEach((ap, i) => {
                        const tr = document.createElement('tr');
                        const rssiPercent = Math.max(0, Math.min(100, (ap.rssi + 100) * 2));
                        tr.innerHTML = `
                            <td>${i + 1}</td>
                            <td>${ap.ssid || '(隐藏网络)'}</td>
                            <td><code>${ap.bssid}</code></td>
                            <td><span class="badge badge-blue">${ap.channel}</span></td>
                            <td>
                                <div class="rssi-bar"><div class="rssi-fill" style="width:${rssiPercent}%"></div></div>
                                <small>${ap.rssi} dBm</small>
                            </td>
                            <td><span class="badge badge-yellow">${ap.encryption}</span></td>
                            <td>
                                <button class="btn btn-danger btn-sm" onclick="addDeauthAP('${ap.bssid}')">全信道攻击</button>
                            </td>
                        `;
                        tbody.appendChild(tr);
                    });
                });
        }
        
        function loadSTAList() {
            fetch('/api/sta-list')
                .then(r => r.json())
                .then(data => {
                    const tbody = document.querySelector('#sta-table tbody');
                    tbody.innerHTML = '';
                    document.getElementById('sta-total').textContent = data.length;
                    
                    data.forEach((sta, i) => {
                        const tr = document.createElement('tr');
                        tr.innerHTML = `
                            <td>${i + 1}</td>
                            <td><code>${sta.mac}</code></td>
                            <td><span class="badge badge-green">${sta.vendor}</span></td>
                            <td><code>${sta.bssid}</code></td>
                            <td>
                                <button class="btn btn-danger btn-sm" onclick="addDeauthSTA('${sta.mac}', '${sta.bssid}')">攻击</button>
                            </td>
                        `;
                        tbody.appendChild(tr);
                    });
                });
        }
        
        function loadDeauthTargets() {
            fetch('/api/deauth-targets')
                .then(r => r.json())
                .then(data => {
                    const tbody = document.querySelector('#deauth-table tbody');
                    tbody.innerHTML = '';
                    document.getElementById('deauth-total').textContent = data.length;
                    
                    data.forEach((t, i) => {
                        const tr = document.createElement('tr');
                        tr.innerHTML = `
                            <td>${i + 1}</td>
                            <td><code>${t.target}</code></td>
                            <td><code>${t.bssid}</code></td>
                            <td><span class="badge ${t.is_broadcast ? 'badge-red' : 'badge-yellow'}">${t.is_broadcast ? '广播' : '单目标'}</span></td>
                            <td><button class="btn btn-danger btn-sm" onclick="removeDeauthTarget(${i})">移除</button></td>
                        `;
                        tbody.appendChild(tr);
                    });
                });
        }
        
        function loadBeaconSSIDs() {
            fetch('/api/beacon-ssids')
                .then(r => r.json())
                .then(data => {
                    const tbody = document.querySelector('#beacon-table tbody');
                    tbody.innerHTML = '';
                    document.getElementById('beacon-total').textContent = data.length;
                    
                    data.forEach((b, i) => {
                        const tr = document.createElement('tr');
                        tr.innerHTML = `
                            <td>${i + 1}</td>
                            <td>${b.ssid}</td>
                            <td><span class="badge ${b.enabled ? 'badge-green' : 'badge-red'}">${b.enabled ? '启用' : '禁用'}</span></td>
                            <td><button class="btn btn-danger btn-sm" onclick="removeBeaconSSID(${i})">移除</button></td>
                        `;
                        tbody.appendChild(tr);
                    });
                });
        }
        
        function startScan() { fetch('/api/scan/start'); setTimeout(loadAPList, 6000); }
        function startSTAScan() { fetch('/api/scan/start-sta'); }
        function stopScan() { fetch('/api/scan/stop'); }
        function clearAll() { fetch('/api/clear-all'); refreshAll(); }
        
        function addDeauthAP(bssid) {
            fetch(`/api/deauth/add?target=FF:FF:FF:FF:FF:FF&bssid=${bssid}&broadcast=1`);
            setTimeout(loadDeauthTargets, 500);
        }
        
        function addDeauthSTA(mac, bssid) {
            fetch(`/api/deauth/add?target=${mac}&bssid=${bssid}`);
            setTimeout(loadDeauthTargets, 500);
        }
        
        function removeDeauthTarget(i) { fetch(`/api/deauth/remove?index=${i}`); setTimeout(loadDeauthTargets, 500); }
        function startDeauth() { fetch('/api/deauth/start'); }
        function stopDeauth() { fetch('/api/deauth/stop'); }
        function clearDeauthTargets() { fetch('/api/deauth/clear'); setTimeout(loadDeauthTargets, 500); }
        
        function addBeaconSSID() {
            const ssid = document.getElementById('new-ssid').value;
            if (ssid) {
                fetch(`/api/beacon/add?ssid=${encodeURIComponent(ssid)}`);
                document.getElementById('new-ssid').value = '';
                setTimeout(loadBeaconSSIDs, 500);
            }
        }
        
        function removeBeaconSSID(i) { fetch(`/api/beacon/remove?index=${i}`); setTimeout(loadBeaconSSIDs, 500); }
        function startBeacon() { fetch('/api/beacon/start'); }
        function stopBeacon() { fetch('/api/beacon/stop'); }
        function clearBeacons() { fetch('/api/beacon/clear'); setTimeout(loadBeaconSSIDs, 500); }
        
        function refreshAll() {
            updateStatus();
            loadAPList();
            loadSTAList();
            loadDeauthTargets();
            loadBeaconSSIDs();
        }
        
        setInterval(refreshAll, 3000);
        refreshAll();
    </script>
</body>
</html>
    )HTML";
}

void handleGetStatus(AsyncWebServerRequest* request) {
    String json = "{";
    json += "\"scan_running\":" + String(scan_running ? "true" : "false") + ",";
    json += "\"deauth_running\":" + String(deauth_running ? "true" : "false") + ",";
    json += "\"beacon_running\":" + String(beacon_running ? "true" : "false") + ",";
    json += "\"ap_count\":" + String(ap_count) + ",";
    json += "\"sta_count\":" + String(sta_count);
    json += "}";
    request->send(200, "application/json", json);
}

void handleGetAPList(AsyncWebServerRequest* request) {
    String json = "[";
    for (int i = 0; i < ap_count; i++) {
        if (i > 0) json += ",";
        json += "{";
        json += "\"ssid\":\"" + ap_list[i].ssid + "\",";
        json += "\"bssid\":\"" + macToString(ap_list[i].bssid) + "\",";
        json += "\"rssi\":" + String(ap_list[i].rssi) + ",";
        json += "\"channel\":" + String(ap_list[i].channel) + ",";
        json += "\"encryption\":\"" + getEncryptionTypeName(ap_list[i].encryption) + "\"";
        json += "}";
    }
    json += "]";
    request->send(200, "application/json", json);
}

void handleGetSTAList(AsyncWebServerRequest* request) {
    String json = "[";
    for (int i = 0; i < sta_count; i++) {
        if (i > 0) json += ",";
        json += "{";
        json += "\"mac\":\"" + macToString(sta_list[i].mac) + "\",";
        json += "\"bssid\":\"" + macToString(sta_list[i].bssid) + "\",";
        json += "\"vendor\":\"" + sta_list[i].vendor + "\"";
        json += "}";
    }
    json += "]";
    request->send(200, "application/json", json);
}

void handleStartScan(AsyncWebServerRequest* request) {
    startAPScan();
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleStopScan(AsyncWebServerRequest* request) {
    stopAllScans();
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleGetDeauthTargets(AsyncWebServerRequest* request) {
    String json = "[";
    for (int i = 0; i < deauth_target_count; i++) {
        if (i > 0) json += ",";
        json += "{";
        json += "\"target\":\"" + macToString(deauth_targets[i].target) + "\",";
        json += "\"bssid\":\"" + macToString(deauth_targets[i].bssid) + "\",";
        json += "\"is_broadcast\":" + String(deauth_targets[i].is_broadcast ? "true" : "false");
        json += "}";
    }
    json += "]";
    request->send(200, "application/json", json);
}

void handleAddDeauthTarget(AsyncWebServerRequest* request) {
    if (request->hasParam("target") && request->hasParam("bssid")) {
        uint8_t target[6], bssid[6];
        stringToMac(request->getParam("target")->value(), target);
        stringToMac(request->getParam("bssid")->value(), bssid);
        bool broadcast = request->hasParam("broadcast") && request->getParam("broadcast")->value() == "1";
        addDeauthTarget(target, bssid, broadcast);
    }
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleRemoveDeauthTarget(AsyncWebServerRequest* request) {
    if (request->hasParam("index")) {
        int idx = request->getParam("index")->value().toInt();
        removeDeauthTarget(idx);
    }
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleStartDeauth(AsyncWebServerRequest* request) {
    startDeauthAttack();
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleStopDeauth(AsyncWebServerRequest* request) {
    stopDeauthAttack();
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleGetBeaconSSIDs(AsyncWebServerRequest* request) {
    String json = "[";
    for (int i = 0; i < beacon_count; i++) {
        if (i > 0) json += ",";
        json += "{";
        json += "\"ssid\":\"" + beacon_ssids[i].ssid + "\",";
        json += "\"enabled\":" + String(beacon_ssids[i].enabled ? "true" : "false");
        json += "}";
    }
    json += "]";
    request->send(200, "application/json", json);
}

void handleAddBeaconSSID(AsyncWebServerRequest* request) {
    if (request->hasParam("ssid")) {
        addBeaconSSID(request->getParam("ssid")->value());
    }
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleRemoveBeaconSSID(AsyncWebServerRequest* request) {
    if (request->hasParam("index")) {
        int idx = request->getParam("index")->value().toInt();
        removeBeaconSSID(idx);
    }
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleStartBeacon(AsyncWebServerRequest* request) {
    startBeaconSpam();
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleStopBeacon(AsyncWebServerRequest* request) {
    stopBeaconSpam();
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void handleClearAll(AsyncWebServerRequest* request) {
    clearAPList();
    clearSTAList();
    clearDeauthTargets();
    request->send(200, "application/json", "{\"status\":\"ok\"}");
}

void registerAPIRoutes(AsyncWebServer* server) {
    server->on("/api/status", HTTP_GET, handleGetStatus);
    server->on("/api/ap-list", HTTP_GET, handleGetAPList);
    server->on("/api/sta-list", HTTP_GET, handleGetSTAList);
    server->on("/api/scan/start", HTTP_GET, handleStartScan);
    server->on("/api/scan/stop", HTTP_GET, handleStopScan);
    server->on("/api/deauth-targets", HTTP_GET, handleGetDeauthTargets);
    server->on("/api/deauth/add", HTTP_GET, handleAddDeauthTarget);
    server->on("/api/deauth/remove", HTTP_GET, handleRemoveDeauthTarget);
    server->on("/api/deauth/start", HTTP_GET, handleStartDeauth);
    server->on("/api/deauth/stop", HTTP_GET, handleStopDeauth);
    server->on("/api/beacon-ssids", HTTP_GET, handleGetBeaconSSIDs);
    server->on("/api/beacon/add", HTTP_GET, handleAddBeaconSSID);
    server->on("/api/beacon/remove", HTTP_GET, handleRemoveBeaconSSID);
    server->on("/api/beacon/start", HTTP_GET, handleStartBeacon);
    server->on("/api/beacon/stop", HTTP_GET, handleStopBeacon);
    server->on("/api/clear-all", HTTP_GET, handleClearAll);
}

void registerStaticRoutes(AsyncWebServer* server) {
    server->on("/", HTTP_GET, [](AsyncWebServerRequest* request) {
        request->send(200, "text/html", getIndexHTML());
    });
}

void initWebServer() {
    server = new AsyncWebServer(WEB_PORT);
    registerStaticRoutes(server);
    registerAPIRoutes(server);
    server->begin();
    Serial.printf("Web服务器启动，访问: http://%s\n", WiFi.softAPIP().toString().c_str());
}
