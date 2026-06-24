#include <GxEPD2_3C.h>
#include <Fonts/FreeMonoBold9pt7b.h>
#include <Fonts/FreeMonoBold12pt7b.h>
#include "time.h"
#include <WiFi.h>

#define CS_PIN 5
#define DC_PIN 17
#define RES_PIN 16
#define BUSY_PIN 4

#define red GxEPD_RED 
#define black GxEPD_BLACK
#define white GxEPD_WHITE


const char* ssid = "CLARO_2G6A80D4";
const char* pass = "SenhacasaABDE98026769*";

const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = -10800;
const int daylightOffset_sec = 0;


int inicio_y = 40;
int larg_col = 57;
int alt_lin = 37;

// A linha correta para a sua tela de 3 cores (GDEY042Z98)
GxEPD2_3C<GxEPD2_420c_GDEY042Z98, GxEPD2_420c_GDEY042Z98::HEIGHT> display(GxEPD2_420c_GDEY042Z98(CS_PIN, DC_PIN, RES_PIN, BUSY_PIN));

void paint_day(int day){
  int coluna = day%7;
  int linha = (day/7) + 1;
  int x_caixa = coluna*larg_col;
  int y_caixa = inicio_y + (linha*alt_lin);
  display.fillRect(x_caixa, y_caixa, larg_col, alt_lin, red);
}

int get_today(){
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  return timeinfo.tm_mday;
}

const char* get_month(){
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  int mes = timeinfo.tm_mon;

  const char* meses[] = {"Janeiro", "Fevereiro", "Marco", "Abril", "Maio", "Junho", "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"};

  return meses[mes];
}

void fill_days(int first_day, int last_day, int today){
  
  display.setFont(&FreeMonoBold12pt7b);
  
  int caixa_hoje = first_day; 
  for (int cont = 1; cont < today; cont++) {
    caixa_hoje++;
  }
  int linha_hoje = (caixa_hoje / 7) + 1;
  //int coluna_hoje = (caixa_hoje % 7);
  //x_caixa_hoje = coluna_hoje * larg_col;
  //y_caixa_hoje = inicio_y + (linha_hoje*alt_lin);


  for (int i = 1; i <=last_day; i++){
    
    display.setTextColor(black);
    int coluna = first_day%7;
    int linha = (first_day/7) + 1;
    int x_caixa = coluna*larg_col;
    int y_caixa = inicio_y + (linha*alt_lin);

    int x_texto = x_caixa + 16; 
    int y_texto = y_caixa + 22;  

    
    if (linha_hoje == linha){
      display.fillRect(x_caixa, y_caixa, larg_col, alt_lin, red);
      display.setTextColor(white);
    }

    if (i == today){
      display.fillRect(x_caixa, y_caixa, larg_col, alt_lin, black);  
      display.setTextColor(white);
    }
   
    display.setCursor(x_texto, y_texto);
    display.print(i);
    first_day++;
  }
}

void mark_x(){
  display.drawLine(2*larg_col, 2*alt_lin, 3*larg_col, 3*alt_lin, black);
  display.drawLine(3*larg_col, 2*alt_lin, 2*larg_col, 3*alt_lin, black);
}

int get_first_day(){
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  struct tm first_day = timeinfo;
  first_day.tm_mday = 1;
  mktime(&first_day);
  int week_first_day = first_day.tm_wday;
  Serial.println(week_first_day);
  return week_first_day;  
}

int get_last_day(){
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  timeinfo.tm_mon += 1;
  timeinfo.tm_mday = 0;
  mktime(&timeinfo);
  int month_last_day = timeinfo.tm_mday;
  return month_last_day;
}

void desenharGrade() {
  display.setFont(&FreeMonoBold9pt7b);
  display.setTextColor(GxEPD_RED);
  display.setCursor(10, 25);
  const char* mes_atual = get_month();
  display.print(mes_atual);

  int inicio_y = 40;
  int larg_col = 57;
  int alt_lin = 37;

  // Linhas verticais 
  int y_final_grade = inicio_y + (7 * alt_lin); 
  for (int i = 0; i <= 7; i++) {
    int x = i * larg_col;
    display.drawLine(x, inicio_y, x, y_final_grade, GxEPD_BLACK);
  }

  // Linhas horizontais 
  int x_final_grade = 7 * larg_col; 
  for (int i = 0; i <= 7; i++) {
    int y = inicio_y + (i * alt_lin);
    display.drawLine(0, y, x_final_grade, y, GxEPD_BLACK);
  }

  // Preenche os dias da semana
  const char* dias[] = {"Dom", "Seg", "Ter", "Qua", "Qui", "Sex", "Sab"};
  for (int i = 0; i < 7; i++) {
    int x_texto = (i * larg_col) + 8; 
    int y_texto = inicio_y + 24;      
    
    // Condição para pintar apenas o "Dom" de vermelho e o resto de preto
    if (i == 0) {
      display.setTextColor(GxEPD_RED);
    } else {
      display.setTextColor(GxEPD_BLACK);
    }

    display.setCursor(x_texto, y_texto);
    display.print(dias[i]);
  }
}

void setup() {
  display.init(115200, true, 50, false);
  display.setRotation(0); // Orientação nativa (Paisagem) corrigida

  Serial.begin(115200);
  Serial.print("Conectando a ");
  Serial.print(ssid);
  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED){
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Wifi connectado.");

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
    Serial.print(".");
  }

  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);

  int first_day = get_first_day();
  int last_day = get_last_day();
  int today = get_today();

  display.setFullWindow();
  display.firstPage();
  
  do {
    display.fillScreen(GxEPD_WHITE);
    //paint_day(first_day);
    fill_days(first_day, last_day, today);
    desenharGrade();
    
  } while (display.nextPage());

  display.hibernate();
}

void loop() {
}