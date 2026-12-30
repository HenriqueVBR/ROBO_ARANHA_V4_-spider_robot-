#include <Bluepad32.h>
#include <ESP32Servo.h>
#include <Arduino.h>

ControllerPtr myControllers[BP32_MAX_CONTROLLERS];

char levantando = 0;

// Perna frontal lado direito
Servo servoMotor1; 
Servo servoMotor2;

// Perna traseira lado direito
Servo servoMotor3; 
Servo servoMotor4; 

// Perna frontal lado esquerdo
Servo servoMotor5; 
Servo servoMotor6; 

// Perna traseira lado esquerdo
Servo servoMotor7; 
Servo servoMotor8; 

int valorM = 0;
int valorMM2 = 0;
int value = 0;
int pos = 0; 

const int ledPin = 2; // LED interno padrão do ESP32

// Função auxiliar para reconectar os servos caso tenham sido desativados (detach)
void conectarServos() {
  if (!servoMotor1.attached()) servoMotor1.attach(16);
  if (!servoMotor2.attached()) servoMotor2.attach(17);
  if (!servoMotor3.attached()) servoMotor3.attach(18);
  if (!servoMotor4.attached()) servoMotor4.attach(19);
  if (!servoMotor5.attached()) servoMotor5.attach(12);
  if (!servoMotor6.attached()) servoMotor6.attach(13);
  if (!servoMotor7.attached()) servoMotor7.attach(14);
  if (!servoMotor8.attached()) servoMotor8.attach(27);
}

// ================= CALLBACKS DO CONTROLE BLUEPAD32 =================
void onConnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_CONTROLLERS; i++) {
    if (myControllers[i] == nullptr) {
      Serial.printf("Controle conectado no slot %d\n", i);
      myControllers[i] = ctl;
      digitalWrite(ledPin, HIGH);
      ctl->setRumble(0x80, 0x10);
      break;
    }
  }
}

void onDisconnectedController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_CONTROLLERS; i++) {
    if (myControllers[i] == ctl) {
      Serial.printf("Controle desconectado do slot %d\n", i);
      myControllers[i] = nullptr;
      digitalWrite(ledPin, LOW);
      break;
    }
  }
}

// ================= LEITURA DO CONTROLE =================
void processGamepad(ControllerPtr ctl) {
  // 4 Botões principais
  if (ctl->a()) {
    conectarServos();
    value = 1; // Ativar motores
    Serial.println("Botão A -> Ativar (value = 1)");
  } 
  else if (ctl->b()) {
    value = 10; // Desativar motores (detach)
    Serial.println("Botão B -> Desativar (value = 10)");
  } 
  else if (ctl->y()) {
    value = 2; // Subir
    Serial.println("Botão Y -> Subir (value = 2)");
  } 
  else if (ctl->x()) {
    value = 3; // Descer
    Serial.println("Botão X -> Descer (value = 3)");
  }
  else if (ctl->r1()) {
    value = 9; // Ajuste de velocidade (antigo '9')
    Serial.println("Botão RB -> Velocidade (value = 9)");
  }

  // Analógico Esquerdo (valores de -512 a 511)
  int eixoX = ctl->axisX();
  int eixoY = ctl->axisY();
  int zonaMorta = 180;

  if (eixoY < -zonaMorta) {
    value = 4; // Frente
  } else if (eixoY > zonaMorta) {
    value = 5; // Trás
  } else if (eixoX > zonaMorta) {
    value = 6; // Girar Direita
  } else if (eixoX < -zonaMorta) {
    value = 7; // Girar Esquerda
  }
}

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(115200);
  Serial.println("Iniciando Robô + Bluepad32...");

  // Aloca os timers PWM do ESP32 para evitar conflito com o Bluetooth
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);

  conectarServos();

  BP32.setup(&onConnectedController, &onDisconnectedController);
}

void loop() { 
  // Atualiza o controle Bluetooth
  bool dataUpdated = BP32.update();
  if (dataUpdated) {
    for (auto myController : myControllers) {
      if (myController && myController->isConnected() && myController->hasData()) {
        if (myController->isGamepad()) {
          processGamepad(myController);
        }
      }
    }
  }

  levantaAbaixa();
  andando();

  if (value == 10) { // Desativa os motores
    servoMotor1.detach();
    servoMotor2.detach();
    servoMotor3.detach();
    servoMotor4.detach();
    servoMotor5.detach();
    servoMotor6.detach();
    servoMotor7.detach();
    servoMotor8.detach();
    levantando = 0;
    value = 0; //evitar ficar em uma fução
  } 
  
  if (levantando == 1) { // Quando está de pé OK
    servoMotor1.write(90);
    servoMotor2.write(180);
    servoMotor3.write(90); 
    servoMotor4.write(180);
    servoMotor5.write(90); 
    servoMotor6.write(180);
    servoMotor7.write(90); 
    servoMotor8.write(180);     
  }
  
  if (levantando == 9) { // Quando está abaixado OK
    servoMotor1.write(90);
    servoMotor2.write(85);
    servoMotor3.write(90); 
    servoMotor4.write(85);
    servoMotor5.write(90); 
    servoMotor6.write(85);
    servoMotor7.write(90); 
    servoMotor8.write(85);  
  }

  // Ativa os motores
  if (value == 1 && levantando == 0) { 
    Serial.println("ATIVADO");
    levantando = 9;
    value = 0;
    delay(500);
  }
  else if (value == 1 && levantando != 0) {
    Serial.println("DESATIVADO");
    levantando = 0;
    value = 0;
    delay(500);
  }

  if (valorMM2 > 600) {
    valorMM2 = 0;  
  }

  if (value == 9 && levantando == 1) {
    valorMM2 = valorMM2 + 200;
    servoMotor2.write(40);
    delay(200);
    servoMotor2.write(90);
    delay(500);
    levantando = 1;
    value = 0;  
  }

  delay(10); // Mantém o Watchdog e o Bluetooth estáveis
}

void levantaAbaixa() {
  if (value == 2 && levantando == 9) { // LEVANTA OK
    Serial.println("LEVANTA");
    valorM = 300 + valorMM2;

    servoMotor1.write(90);
    servoMotor2.write(85);
    servoMotor3.write(90); 
    servoMotor4.write(85);
    servoMotor5.write(90); 
    servoMotor6.write(85);
    servoMotor7.write(90); 
    servoMotor8.write(85);  
    delay(valorM);

    servoMotor1.write(90);
    servoMotor2.write(120);
    servoMotor3.write(90); 
    servoMotor4.write(120);
    servoMotor5.write(90); 
    servoMotor6.write(120);
    servoMotor7.write(90); 
    servoMotor8.write(120);  
    delay(valorM);

    levantando = 1;
    value = 0;  
  }

  valorM = 1000 + valorMM2;  
  if (value == 3 && levantando == 1) { // ABAIXA OK
    Serial.println("ABAIXA");
    for (pos = 180; pos >= 85; pos -= 1) { 
      servoMotor1.write(90);
      servoMotor2.write(pos);
      servoMotor3.write(90); 
      servoMotor4.write(pos);
      servoMotor5.write(90); 
      servoMotor6.write(pos);
      servoMotor7.write(90); 
      servoMotor8.write(pos);
      delay(15);                       
    }
    delay(valorM);
    levantando = 9;
    value = 0;
  }
}

void andando() {
  if (value == 4 && levantando == 1) { // Vai para a frente OK
    valorM = 100 + valorMM2;
    // PERNA FRONTAL ESQUERDA
    servoMotor2.write(130);
    delay(valorM);
    servoMotor1.write(150); 
    delay(valorM);
    servoMotor2.write(180);
    delay(valorM); 

    // PERNA TRASEIRA DIREITA
    servoMotor8.write(130);
    delay(valorM);
    servoMotor7.write(30); 
    delay(valorM);
    servoMotor8.write(180);
    delay(valorM); 

    // PERNA TRASEIRA ESQUERDA
    servoMotor4.write(130);
    delay(valorM);
    servoMotor3.write(150); 
    delay(valorM);
    servoMotor4.write(180);
    delay(valorM); 

    // PERNA FRONTAL DIREITA
    servoMotor6.write(130);
    delay(valorM);
    servoMotor5.write(30); 
    delay(valorM);
    servoMotor6.write(180);
    delay(valorM); 

    value = 0;
  }  
                      
  if (value == 5 && levantando == 1) { // Vai para trás OK
    valorM = 100 + valorMM2;
    // PERNA FRONTAL ESQUERDA
    servoMotor2.write(130);
    delay(valorM);
    servoMotor1.write(30); 
    delay(valorM);
    servoMotor2.write(180);
    delay(valorM); 

    // PERNA TRASEIRA DIREITA
    servoMotor8.write(130);
    delay(valorM);
    servoMotor7.write(150); 
    delay(valorM);
    servoMotor8.write(180);
    delay(valorM); 

    // PERNA TRASEIRA ESQUERDA
    servoMotor4.write(130);
    delay(valorM);
    servoMotor3.write(30); 
    delay(valorM);
    servoMotor4.write(180);
    delay(valorM); 

    // PERNA FRONTAL DIREITA
    servoMotor6.write(130);
    delay(valorM);
    servoMotor5.write(150); 
    delay(valorM);
    servoMotor6.write(180);
    delay(valorM); 

    value = 0;
  }

  if (value == 6 && levantando == 1) { // Girando para a direita OK
    valorM = 100 + valorMM2;
    // PERNA FRONTAL ESQUERDA
    servoMotor2.write(130);
    delay(valorM);
    servoMotor1.write(30); 
    delay(valorM);
    servoMotor2.write(180);
    delay(valorM); 

    // PERNA TRASEIRA DIREITA
    servoMotor8.write(130);
    delay(valorM);
    servoMotor7.write(30); 
    delay(valorM);
    servoMotor8.write(180);
    delay(valorM); 

    // PERNA TRASEIRA ESQUERDA
    servoMotor4.write(130);
    delay(valorM);
    servoMotor3.write(30); 
    delay(valorM);
    servoMotor4.write(180);
    delay(valorM); 

    // PERNA FRONTAL DIREITA
    servoMotor6.write(130);
    delay(valorM);
    servoMotor5.write(30); 
    delay(valorM);
    servoMotor6.write(180);
    delay(valorM); 

    value = 0;  
  }

  if (value == 7 && levantando == 1) { // Girando para a esquerda OK
    valorM = 100 + valorMM2;
    // PERNA FRONTAL ESQUERDA
    servoMotor2.write(130);
    delay(valorM);
    servoMotor1.write(150); 
    delay(valorM);
    servoMotor2.write(180);
    delay(valorM); 

    // PERNA TRASEIRA DIREITA
    servoMotor8.write(130);
    delay(valorM);
    servoMotor7.write(150); 
    delay(valorM);
    servoMotor8.write(180);
    delay(valorM); 

    // PERNA TRASEIRA ESQUERDA
    servoMotor4.write(130);
    delay(valorM);
    servoMotor3.write(150); 
    delay(valorM);
    servoMotor4.write(180);
    delay(valorM); 

    // PERNA FRONTAL DIREITA
    servoMotor6.write(130);
    delay(valorM);
    servoMotor5.write(150); 
    delay(valorM);
    servoMotor6.write(180);
    delay(valorM); 

    value = 0; 
  }
}
