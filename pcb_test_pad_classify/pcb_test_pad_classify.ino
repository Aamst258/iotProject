#include <EloquentTinyML.h>

#define NUMBER_OF_INPUTS 5 
#define NUMBER_OF_OUTPUTS 2
// in future projects you may need to tweek this value: it's a trial and error process
//#define TENSOR_ARENA_SIZE 3*1024  // Since the size is 2960 here, this needs to be 
// changed from 2*1024 to 3*1024

#include "pcb_model_esp32.h"
#define TENSOR_ARENA_SIZE 5*1024  // Since the size is 3836 for more improved Sine model

Eloquent::TinyML::TfLite<NUMBER_OF_INPUTS, NUMBER_OF_OUTPUTS, TENSOR_ARENA_SIZE> ml;

void setup() {
    Serial.begin(115200);
   
    ml.begin(pcb_model_esp32);
}

float fResult[NUMBER_OF_OUTPUTS] = {0};
float fRes = NULL;

void loop() {

// ['X', 'Y', 'R', 'G', 'B']
// File: processed_data.csv:Line no. 417609:  : Input1
    float input1[] = { 0.814507772,0.592544987,0.517647059,0.654901961,0.615686275};
// Expected output1: [0.00, 1.00] // test pad pixel

// ['X', 'Y', 'R', 'G', 'B']
// File: processed_data.csv:Line no. 51:  : Input2
    float input2[] = {0.159585492,0.0,0.2,0.466666667,0.317647059};
// Expected output2: [1.00,0.00]   not a test pad pixel

// ['X', 'Y', 'R', 'G', 'B']
// File: processed_data.csv:Line no. 723216:  : Input3
    float input3[] = {0.650777202,	1.0,	0.552941176,	0.803921569,	0.658823529};
// Expected output3: [1.00,0.00]  not a test pad pixel


// ['X', 'Y', 'R', 'G', 'B']
// File: processed_data.csv:Line no. 33911:  : Input4
    float input4[] = {0.844559585,	0.05655527,	0.529411765,	0.580392157	,0.615686275};
// Expected output4: [0.00, 1.00] // test pad pixel 
// if the output is 1.00 then the pixel is not of grey test pad
// if the output is 0.00 then the pixel is one of the grey test pad pixel  

    initfResult(fResult);
    fRes = ml.predict(input1, fResult);
    Serial.print("\nThe output value returned for input1 is:\n");
    Serial.println(fRes);
    displayOutput(fResult);  

    initfResult(fResult);
    fRes = ml.predict(input2, fResult);
    Serial.print("\nThe output value returned for input2 is:\n");
    Serial.println(fRes);
    displayOutput(fResult);      
    Serial.println();

    initfResult(fResult);
    fRes = ml.predict(input3, fResult);
    Serial.print("\nThe output value returned for input3 is:\n");
    Serial.println(fRes);
    displayOutput(fResult);    
  
    initfResult(fResult);
    fRes = ml.predict(input4, fResult);
    Serial.print("\nThe output value returned for input4 is:\n");
    Serial.println(fRes);
    displayOutput(fResult);  

    delay(5000);
     // 5 milliseconds of delay between two plots
}

void initfResult(float *fResult){
  
    for(int i = 0; i < NUMBER_OF_OUTPUTS; i++){
       fResult[i] = 0.0f;
    }
} // end of displayOutput()

void displayOutput(float *fResult){
  
    for(int i = 0; i < NUMBER_OF_OUTPUTS; i++){
        Serial.print(fResult[i]);
        Serial.print(" ");
    }
} // end of displayOutput()
