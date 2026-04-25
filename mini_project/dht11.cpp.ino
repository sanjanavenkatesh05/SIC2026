#include <WiFi.h>
#include <DHT.h>

// =============================
// WIFI SETTINGS
// =============================
const char* ssid = "nameless";
const char* password = "12345678";

// =============================
// DHT11 SENSOR
// Data pin connected to GPIO12
// =============================
#define DHTPIN 4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// =============================
// LED PINS
// =============================
const int Wled = 19;
const int Oled = 21;
const int Bled = 22;
const int Gled = 23;

// =============================
WiFiServer server(80);

// =============================
// SETUP
// =============================
void setup() {
  Serial.begin(115200);
  delay(1000);

  pinMode(Wled, OUTPUT);
  pinMode(Oled, OUTPUT);
  pinMode(Bled, OUTPUT);
  pinMode(Gled, OUTPUT);

  digitalWrite(Wled, LOW);
  digitalWrite(Oled, LOW);
  digitalWrite(Bled, LOW);
  digitalWrite(Gled, LOW);

  dht.begin();

  WiFi.begin(ssid, password);

  Serial.println("Connecting to WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  server.begin();
  Serial.println("Web server started");
}

// =============================
// LOOP
// =============================
void loop() {

  WiFiClient client = server.available();

  if (!client) return;

  client.setTimeout(50);

  String request = client.readStringUntil('\r');
  client.readStringUntil('\n');

  Serial.println(request);

  // =============================
  // LED CONTROL
  // =============================
  if (request.indexOf("GET /white/on") >= 0) digitalWrite(Wled, HIGH);
  if (request.indexOf("GET /white/off") >= 0) digitalWrite(Wled, LOW);

  if (request.indexOf("GET /orange/on") >= 0) digitalWrite(Oled, HIGH);
  if (request.indexOf("GET /orange/off") >= 0) digitalWrite(Oled, LOW);

  if (request.indexOf("GET /blue/on") >= 0) digitalWrite(Bled, HIGH);
  if (request.indexOf("GET /blue/off") >= 0) digitalWrite(Bled, LOW);

  if (request.indexOf("GET /green/on") >= 0) digitalWrite(Gled, HIGH);
  if (request.indexOf("GET /green/off") >= 0) digitalWrite(Gled, LOW);

  // =============================
  // READ DHT11
  // =============================
  float temp = dht.readTemperature();
  float hum  = dht.readHumidity();

  if (isnan(temp)) temp = 0;
  if (isnan(hum)) hum = 0;

  // =============================
  // HTML RESPONSE
  // =============================
  client.println("HTTP/1.1 200 OK");
  client.println("Content-Type: text/html");
  client.println("Connection: close");
  client.println();

  client.println("<!DOCTYPE html>");
  client.println("<html>");
  client.println("<head>");
  client.println("<meta charset='UTF-8'>");
  client.println("<meta name='viewport' content='width=device-width, initial-scale=1'>");
  client.println("<title>Weather Dashboard</title>");

  client.println("<style>");
  client.println("@import url('https://fonts.googleapis.com/css2?family=Poppins:wght@300;400;600;700&display=swap');");
  
  // Full screen styling
  client.println("body { margin: 0; padding: 0; font-family: 'Poppins', sans-serif; background: linear-gradient(135deg, #1e3c72 0%, #2a5298 100%); color: #fff; min-height: 100vh; overflow-x: hidden; }");
  client.println(".container { padding: 40px 5%; box-sizing: border-box; min-height: 100vh; display: flex; flex-direction: column; justify-content: center; }");
  
  // Header styling
  client.println(".header { margin-bottom: 40px; text-align: center; }");
  client.println(".icon { font-size: 100px; text-shadow: 0 8px 20px rgba(0,0,0,0.3); line-height: 1; margin-bottom: 10px; }");
  client.println(".temp { font-size: 110px; font-weight: 300; margin: 0; text-shadow: 0 8px 20px rgba(0,0,0,0.3); line-height: 1; }");
  client.println(".sub { font-size: 18px; font-weight: 600; opacity: 0.9; letter-spacing: 2px; text-transform: uppercase; margin-top: 15px; color: #82b1ff; }");
  
  // Grid layout for responsiveness
  client.println(".grid { display: grid; grid-template-columns: 1fr; gap: 30px; width: 100%; max-width: 1400px; margin: 0 auto; }");
  client.println("@media (min-width: 900px) { .grid { grid-template-columns: 1fr 1fr; } .header { display: flex; align-items: center; justify-content: center; gap: 30px; margin-bottom: 60px; } .header-text { text-align: left; } .icon { margin-bottom: 0; font-size: 130px; } .temp { font-size: 140px; } }");
  
  // Glassmorphism panels
  client.println(".panel { background: rgba(0, 0, 0, 0.2); backdrop-filter: blur(20px); -webkit-backdrop-filter: blur(20px); border-radius: 24px; padding: 35px; border: 1px solid rgba(255, 255, 255, 0.1); box-shadow: 0 20px 50px rgba(0,0,0,0.2); }");
  client.println(".title { font-size: 15px; text-transform: uppercase; letter-spacing: 2px; margin-bottom: 25px; color: #82b1ff; font-weight: 700; border-bottom: 1px solid rgba(255,255,255,0.1); padding-bottom: 15px; }");
  client.println(".row { display: flex; justify-content: space-between; align-items: center; margin: 25px 0; font-size: 18px; font-weight: 400; }");
  
  // Buttons
  client.println(".btn-group { display: flex; gap: 15px; }");
  client.println("button { border: none; padding: 14px 28px; border-radius: 12px; font-size: 15px; font-family: inherit; font-weight: 700; color: #fff; cursor: pointer; transition: all 0.2s ease; box-shadow: 0 4px 12px rgba(0,0,0,0.2); letter-spacing: 1px; }");
  client.println("button:active { transform: scale(0.92); box-shadow: 0 2px 5px rgba(0,0,0,0.2); }");
  client.println(".on { background: #00e676; text-shadow: 0 1px 2px rgba(0,0,0,0.2); }");
  client.println(".off { background: #ff1744; text-shadow: 0 1px 2px rgba(0,0,0,0.2); }");
  client.println(".on:hover { background: #00c853; transform: translateY(-3px); box-shadow: 0 8px 20px rgba(0, 230, 118, 0.4); }");
  client.println(".off:hover { background: #d50000; transform: translateY(-3px); box-shadow: 0 8px 20px rgba(255, 23, 68, 0.4); }");
  client.println("</style>");

  client.println("<script>");
  client.println("function send(url){fetch(url);}");
  client.println("setTimeout(function(){location.reload();},5000);");
  client.println("</script>");

  client.println("</head>");
  client.println("<body>");
  client.println("<div class='container'>");

  // HEADER
  client.println("<div class='header'>");
  client.println("<div class='icon'>🌤️</div>");
  client.println("<div class='header-text'>");
  client.printf("<div class='temp'>%.1f&deg;</div>\n", temp);
  client.println("<div class='sub'>Indoor Climate</div>");
  client.println("</div></div>");

  // GRID CONTAINER FOR PANELS
  client.println("<div class='grid'>");

  // SENSOR PANEL
  client.println("<div class='panel'>");
  client.println("<div class='title'>Environment Details</div>");
  client.println("<div class='row'><span>Humidity</span>");
  client.printf("<span><strong>%.1f%%</strong></span></div>\n", hum);

  client.println("<div class='row'><span>Status</span>");
  if (temp > 32)
    client.println("<span><strong>Hot 🔥</strong></span></div>");
  else if (temp > 25)
    client.println("<span><strong>Warm ☀️</strong></span></div>");
  else
    client.println("<span><strong>Cool ❄️</strong></span></div>");
  client.println("</div>");

  // LED PANEL
  client.println("<div class='panel'>");
  client.println("<div class='title'>Lighting Controls</div>");

  client.println("<div class='row'><span>White Light</span><div class='btn-group'>");
  client.println("<button class='on' onclick=\"send('/white/on')\">ON</button>");
  client.println("<button class='off' onclick=\"send('/white/off')\">OFF</button>");
  client.println("</div></div>");

  client.println("<div class='row'><span>Orange Light</span><div class='btn-group'>");
  client.println("<button class='on' onclick=\"send('/orange/on')\">ON</button>");
  client.println("<button class='off' onclick=\"send('/orange/off')\">OFF</button>");
  client.println("</div></div>");

  client.println("<div class='row'><span>Blue Light</span><div class='btn-group'>");
  client.println("<button class='on' onclick=\"send('/blue/on')\">ON</button>");
  client.println("<button class='off' onclick=\"send('/blue/off')\">OFF</button>");
  client.println("</div></div>");

  client.println("<div class='row'><span>Green Light</span><div class='btn-group'>");
  client.println("<button class='on' onclick=\"send('/green/on')\">ON</button>");
  client.println("<button class='off' onclick=\"send('/green/off')\">OFF</button>");
  client.println("</div></div>");

  client.println("</div>"); // End of LED Panel
  
  client.println("</div>"); // End of Grid
  client.println("</div>"); // End of Container
  client.println("</body>");
  client.println("</html>");

  client.stop();
}