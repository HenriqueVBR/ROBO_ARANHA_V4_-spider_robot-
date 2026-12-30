//#include <Servo.h>
#include <ESP32Servo.h>
#include <Arduino.h>
//char leitura = 0;//varialvel grava um cracter
char levantando=0;//varialvel grava um cracter
  //***************************************
  //perna frontal lado direito
Servo servoMotor1; 
Servo servoMotor2;

    //perna traseira lado direito
Servo servoMotor3; 
Servo servoMotor4; 

  //***************************************

    //perna frontal lado esquerdo
Servo servoMotor5; 
Servo servoMotor6; 

    //perna traseira lado esquerdo
Servo servoMotor7; 
Servo servoMotor8; 

  //***************************************
int valorM=0;
int valorMM2=0; // nova parte 2021
 
//variavel responsavel em receber os dados
int value =0;

int BT1 = 23;
int BT2 = 22;
int BT3 = 21;

char estadoBT = 0;

int pos = 0; 

void setup() 
{
Serial.begin(9600);
Serial.println("Pronto para receber dados");
  //perna frontal lado direito  
servoMotor1.attach(16); 
servoMotor2.attach(17); 

  //perna traseira lado direito
servoMotor3.attach(18); 
servoMotor4.attach(19); 

  //***************************************

  //perna frontal lado esquerdo
servoMotor5.attach(12); 
servoMotor6.attach(13); 

  //perna traseira lado esquerdo
servoMotor7.attach(14); 
servoMotor8.attach(27);
}

void loop() 
{ 
  if (Serial.available() > 0) 
  {
  char estadoBT = Serial.read();
  //Serial.println("DIFERENTE DE ZERO");
  Serial.println(estadoBT);
  if(estadoBT == '0')
  {
  value = 10;
  }
      if(estadoBT == '1')
      {
        value = 1;
      }
          if(estadoBT == '2')
          {
            value = 2;
          }
              if(estadoBT == '3')
              {
                value = 3;
              }
                  if(estadoBT == '4')
                  {
                   value = 4;
                  }
                      if(estadoBT == '5')
                      {
                        value = 5;
                      }
                          if(estadoBT == '6')
                          {
                            value = 6;
                          }
                              if(estadoBT == '7')
                              {
                                value = 7;
                              }
                                  if(estadoBT == '8')
                                  {
                                    value = 8;
                                  }
                                      if(estadoBT == '9')
                                      {
                                        value = 9;
                                      }
          }
  levantaAbaixa();
  andando();


if(value==10)//destiva os motores 
{ 
servoMotor1.detach();
servoMotor2.detach();
servoMotor3.detach();
servoMotor4.detach();
  servoMotor5.detach();
  servoMotor6.detach();
  servoMotor7.detach();
  servoMotor8.detach();
  levantando=0;
      value=0;
} 

/*if(levantando==9)//ativa os motoress 
{
  servoMotor1.write(90); // 0 para frente
  servoMotor2.write(85); // 180 nao erguido
  servoMotor3.write(90); 
  servoMotor4.write(85);
  servoMotor5.write(90); 
  servoMotor6.write(85);
  servoMotor7.write(90); 
  servoMotor8.write(85);
}*/   
  
  if(levantando==1) //quando esta de pe OK
{ 
    //perna frontal lado direito
  servoMotor1.write(90); // 0 para frente
  servoMotor2.write(180); // 180 nao erguido
  
  //perna traseira lado direito
  servoMotor3.write(90); 
  servoMotor4.write(180);
  
  //perna frontal lado esquerdo
  servoMotor5.write(90); // 180 para frente 
  servoMotor6.write(180); // 0 nao erguido

  //perna traseira lado esquerdo
  servoMotor7.write(90); 
  servoMotor8.write(180);     
}
  
  if(levantando==9) //quando esta abaixado OK
{  
    //perna frontal lado direito
  servoMotor1.write(90); // 0 para frente
  servoMotor2.write(85); // 180 nao erguido
  
  //perna traseira lado direito
  servoMotor3.write(90); 
  servoMotor4.write(85);
 
  
  //perna frontal lado esquerdo
  servoMotor5.write(90); // 180 para frente 
  servoMotor6.write(85); // 0 nao erguido

  //perna traseira lado esquerdo
  servoMotor7.write(90); 
  servoMotor8.write(85);  
}

//recebe na variavel value o Status ATIVA E DESATIVA OS MOTORES
if(value==1 && levantando==0)
{ 
  Serial.println("ATIVADO");
  levantando=9;
      value=0;
   delay(1000);
}
else if(value==1 && levantando!=0) 
{
  Serial.println("DESTIVADO");
  levantando=0;
      value=0;
  delay(1000);
}

if(valorMM2>600)//ajuste de velocidade dos mototres 
{
valorMM2=0;  
}

if(value==9)//ajuste de velocidade do delay dos motores 
{ 
  valorMM2=valorMM2+200;
  servoMotor2.write(40); // 180 nao erguido
  delay(200);
  servoMotor2.write(90); // 180 nao erguido
  delay(500);
  levantando=1;//aqui ativa o IF (linha164) como os motores devem ficar depois que levantar
  value=0;  
}

}////////////////////////////////////// FINAL VOID LOOP

void levantaAbaixa()
{
if(value==2&&levantando==9) //LEVANTA OK
{   
  Serial.println("LEVANTA");

  valorM=300+valorMM2;//indica o tempo que os motores devem ficar nesse angulo
    //perna frontal lado direito
  servoMotor1.write(90); // 0 para frente
  servoMotor2.write(85); // 180 nao erguido
  
  //perna traseira lado direito
  servoMotor3.write(90); 
  servoMotor4.write(85);
 
  
  //perna frontal lado esquerdo
  servoMotor5.write(90); // 180 para frente 
  servoMotor6.write(85); // 0 nao erguido

  //perna traseira lado esquerdo
  servoMotor7.write(90); 
  servoMotor8.write(85);  
  delay(valorM);
      //***************************************
        //perna frontal lado direito
      servoMotor1.write(90); // 0 para frente
      servoMotor2.write(120); // 180 nao erguido
      
      //perna traseira lado direito
      servoMotor3.write(90); 
      servoMotor4.write(120);
     
      
      //perna frontal lado esquerdo
      servoMotor5.write(90); // 180 para frente 
      servoMotor6.write(120); // 0 nao erguido

      //perna traseira lado esquerdo
      servoMotor7.write(90); 
      servoMotor8.write(120);  
      delay(valorM);

    levantando=1;//aqui ativa o IF (linha164) como os motores devem ficar depois que levantar
    value=0;  
}
       valorM=1000+valorMM2;  
       if(value==3&&levantando==1) //ABAIXA OK
        {   
         
      for (pos = 180; pos >= 85; pos -= 1) { 
                  //perna frontal lado direito
      servoMotor1.write(90); // 0 para frente
      servoMotor2.write(pos); // 180 nao erguido
      
      //perna traseira lado direito
      servoMotor3.write(90); 
      servoMotor4.write(pos);
     
      
      //perna frontal lado esquerdo
      servoMotor5.write(90); // 180 para frente 
      servoMotor6.write(pos); // 0 nao erguido

      //perna traseira lado esquerdo
      servoMotor7.write(90); 
      servoMotor8.write(pos);
        delay(15);                       
      }
      delay(valorM);
              //perna frontal lado direito
                servoMotor1.write(90); // 0 para frente
                servoMotor2.write(85); // 180 nao erguido
                
                //perna traseira lado direito
                servoMotor3.write(90); 
                servoMotor4.write(85);
              
                
                //perna frontal lado esquerdo
                servoMotor5.write(90); // 180 para frente 
                servoMotor6.write(85); // 0 nao erguido

                //perna traseira lado esquerdo
                servoMotor7.write(90); 
                servoMotor8.write(85);  
                delay(valorM);

          levantando=9;//aqui ativa o IF (linha197) como os motores devem ficar depois que abaixar 
                value=0; 
        }
}///////////////////FINAL VOID LEVNAT ABAIXA


void andando()
{

  if(value==4&&levantando==1) //vai para a frente OK
  {   
  valorM=100+valorMM2;
  //PERNA FRONTAL ESQUERDA
  servoMotor2.write(130);
  delay(valorM);
  servoMotor1.write(150); 
  delay(valorM);
  servoMotor2.write(180);
  delay(valorM); 

  //PERNA TRASEIRA DIREITA
  servoMotor8.write(130);
  delay(valorM);
  servoMotor7.write(30); 
  delay(valorM);
  servoMotor8.write(180);
  delay(valorM); 

  //PERNA TRASEIRA ESQUERDA
  servoMotor4.write(130);
  delay(valorM);
  servoMotor3.write(150); 
  delay(valorM);
  servoMotor4.write(180);
  delay(valorM); 

  //PERNA FRONTAL DIREITA
  servoMotor6.write(130);
  delay(valorM);
  servoMotor5.write(30); 
  delay(valorM);
  servoMotor6.write(180);
  delay(valorM); 

  value=0;
  }  
                      
      if(value==5&&levantando==1) //vai para tras OK
      {    
      valorM=100+valorMM2;
        //PERNA FRONTAL ESQUERDA
        servoMotor2.write(130);
        delay(valorM);
        servoMotor1.write(30); 
        delay(valorM);
        servoMotor2.write(180);
        delay(valorM); 

        //PERNA TRASEIRA DIREITA
        servoMotor8.write(130);
        delay(valorM);
        servoMotor7.write(150); 
        delay(valorM);
        servoMotor8.write(180);
        delay(valorM); 

        //PERNA TRASEIRA ESQUERDA
        servoMotor4.write(130);
        delay(valorM);
        servoMotor3.write(30); 
        delay(valorM);
        servoMotor4.write(180);
        delay(valorM); 

        //PERNA FRONTAL DIREITA
        servoMotor6.write(130);
        delay(valorM);
        servoMotor5.write(150); 
        delay(valorM);
        servoMotor6.write(180);
        delay(valorM); 
      value=0; //zerar para não ficar preso no loop
      }

          if(value==6&&levantando==1)//girando para a direita OK
          {   
          valorM=100+valorMM2;
            //PERNA FRONTAL ESQUERDA
            servoMotor2.write(130);
            delay(valorM);
            servoMotor1.write(30); 
            delay(valorM);
            servoMotor2.write(180);
            delay(valorM); 

            //PERNA TRASEIRA DIREITA
            servoMotor8.write(130);
            delay(valorM);
            servoMotor7.write(30); 
            delay(valorM);
            servoMotor8.write(180);
            delay(valorM); 

            //PERNA TRASEIRA ESQUERDA
            servoMotor4.write(130);
            delay(valorM);
            servoMotor3.write(30); 
            delay(valorM);
            servoMotor4.write(180);
            delay(valorM); 

            //PERNA FRONTAL DIREITA
            servoMotor6.write(130);
            delay(valorM);
            servoMotor5.write(30); 
            delay(valorM);
            servoMotor6.write(180);
            delay(valorM); 
          value=0;  
          }

              if(value==7&&levantando==1)//girando para a esquerda OK
              {   
              valorM=100+valorMM2;
                //PERNA FRONTAL ESQUERDA
                servoMotor2.write(130);
                delay(valorM);
                servoMotor1.write(150); 
                delay(valorM);
                servoMotor2.write(180);
                delay(valorM); 

                //PERNA TRASEIRA DIREITA
                servoMotor8.write(130);
                delay(valorM);
                servoMotor7.write(150); 
                delay(valorM);
                servoMotor8.write(180);
                delay(valorM); 

                //PERNA TRASEIRA ESQUERDA
                servoMotor4.write(130);
                delay(valorM);
                servoMotor3.write(150); 
                delay(valorM);
                servoMotor4.write(180);
                delay(valorM); 

                //PERNA FRONTAL DIREITA
                servoMotor6.write(130);
                delay(valorM);
                servoMotor5.write(150); 
                delay(valorM);
                servoMotor6.write(180);
                delay(valorM); 
              value=0; 
              }
}/////////////////////// FINAL VOID ANDANDO

