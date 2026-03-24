#include <Arduino.h>
#include <WiFi.h>

const char* SSID     = "iPhone de Yuri";
const char* PASSWORD = "10203040";

// ─── Escaneia e imprime as redes disponíveis ─────────────────────────────────
void scanWifi() {
  Serial.println("\n[SCAN] Procurando redes...");
  int n = WiFi.scanNetworks();

  if (n == 0) {
    Serial.println("[SCAN] Nenhuma rede encontrada.");
  } else {
    Serial.printf("[SCAN] %d rede(s) encontrada(s):\n", n);
    for (int i = 0; i < n; i++) {
      Serial.printf("  %d) %-30s  RSSI: %d dBm  %s\n",
        i + 1,
        WiFi.SSID(i).c_str(),
        WiFi.RSSI(i),
        (WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "Aberta" : "Criptografada"
      );
    }
  }
  WiFi.scanDelete();
}

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("\nIniciando...");

  WiFi.mode(WIFI_STA);

  // ─── 1. Scan ─────────────────────────────────────────────────────────────
  scanWifi();

  // ─── 2. Conectar ─────────────────────────────────────────────────────────
  Serial.printf("\n[WiFi] Conectando a: %s\n", SSID);
  WiFi.begin(SSID, PASSWORD);

  // ─── 3. Aguardar com timeout de 15s ──────────────────────────────────────
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 30) {
    delay(500);
    Serial.print(".");
    tentativas++;
  }

  // ─── 4. Resultado ────────────────────────────────────────────────────────
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n[WiFi] Conectado!");
    Serial.print("[WiFi] IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n[WiFi] Falha ao conectar. Verifique SSID/senha.");
  }
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("[WiFi] Conexao perdida. Reconectando...");
    WiFi.reconnect();
    delay(5000);
  }
}
