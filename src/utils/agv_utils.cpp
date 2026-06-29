
#include <Arduino.h>
#include "utils/agv_utils.h"
#include "agv_config.h"

/*************************************************************
 *  Some string functions 
 * **********************************************************/
int __strLen(const char str[])
{  
    int length=0;
    while(str[length] != '\0')
        length++;

    return length;
}



int __strSubStringCopy(const char src[],char dest[], int startIdx, int charsToCopy)
{  

    if(charsToCopy <=0)
        return AGV_WARNING;
        
    int srcIdx = 0;
    int destIdx = startIdx;
    for( ; ; )
    {
        if(src[srcIdx] == '\0') // if we find an early string end!!
           break;
        
        dest[destIdx]=src[srcIdx];

        srcIdx++;
        destIdx++;

        if(srcIdx == charsToCopy)
          break;
    }

    //dest[destIdx] = '\0';
    return AGV_OK;
}


int __strCopy(char src[],char dest[])
{  
   int counter = 0;
   while(src[counter] != '\0')
   {
      dest[counter] = src[counter];
      counter++;
   } 
   dest[counter] = '\0';

   return counter;
}


void seedRandomGenerator() {
    // Verwende verschiedene Quellen zur Verbesserung der Zufälligkeit
    uint32_t randomValue = esp_random();           // Hardware-Zufallszahl
    randomValue ^= analogRead(A0);                 // Kombiniere mit einer ADC-Lesung (A0-Pin)
    randomValue ^= millis();                       // Kombiniere mit millis()

    // Seed für den Standard-Zufallszahlengenerator setzen
    srand(randomValue);
}

void generateRandomApiKey(char *apiKey, int length) {
    // Get the current time in milliseconds
    long long d = (long long)time(NULL) * 1000;

    // Seed the random number generator
    seedRandomGenerator();

    const char *hexChars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ!#%&";
    const int numOfLetters = __strLen(hexChars);
    int i;

    for (i = 0; i < length; i++) {
            apiKey[i] = hexChars[rand() % numOfLetters];
    }

    apiKey[16] = '\0'; // Null-terminate the string
}

String generateRandomApiKey(int length) {
    // Erzeuge ein char-Array als Puffer für den API-Schlüssel
    char apiKey[length + 1]; // +1 für das Null-Terminierungszeichen

    // Rufe die Originalfunktion auf
    generateRandomApiKey(apiKey, length);

    // Konvertiere das char-Array in einen String und gib es zurück
    return String(apiKey);
}


String __getRandomHostname()
{
    const char *prefix = "agv_";
    const int totalLength = 10;
    const int randomPartLength = totalLength - strlen(prefix);

    const char *validChars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const int numOfLetters = strlen(validChars);

    String hostname = prefix; // Start mit festem Präfix

    seedRandomGenerator();

    // Generiere den zufälligen Teil der SSID
    for (int i = 0; i < randomPartLength; i++)
    {
        hostname += validChars[rand() % numOfLetters];
    }

    return hostname;
}

void generateUUID(char *uuid) {
    // Get the current time in milliseconds
    long long d = (long long)time(NULL) * 1000;

    // Seed the random number generator
    seedRandomGenerator();

    const char *hexChars = "0123456789abcdef";
    int i;

    for (i = 0; i < 36; i++) {
        if (i == 8 || i == 13 || i == 18 || i == 23) {
            uuid[i] = '-';
        } else if (i == 14) {
            uuid[i] = '4'; // UUID version 4
        } else if (i == 19) {
            uuid[i] = hexChars[(rand() % 4) + 8]; // UUID variant
        } else {
            uuid[i] = hexChars[rand() % 16];
        }
    }

    uuid[36] = '\0'; // Null-terminate the string
}


// bool parseDouble(String value, double &result) {
//     char* end;
//     result = strtod(value.c_str(), &end);  // Konvertiere String zu Double
//     if (end == value.c_str()) {
//         return true;  // Fehler: Ungültiger Double-Wert
//     }
//     return false;  // Erfolg: Gültiger Double-Wert
// }

bool parseDouble(String text, double &value)
{
   return parseDouble(text.c_str(), value);
}

bool parseDouble(const char* text, double &value)
{
    int sign = 1;
    int idx = 0;

    const int INT_PART = 0;
    const int FRACT_PART = 1;
    int parserState = INT_PART;

    value=0.0;

    // check for neg sign
    if (text[idx] == '-') 
    {
        sign = -1;
        idx++;

        // if just on neg sign, no numbers.
        if(text[idx] == '\0')
            return true;
    }

    double intPart = 0.0;
    double fracPart = 0.0;
    double fraction = 0.1;
    
    for ( ; text[idx] != '\0'; idx++)
    {
        if(parserState == INT_PART)
        {
            if(text[idx] >= '0' && text[idx] <= '9')
                intPart = intPart * 10 + (text[idx] - '0');
            else if(text[idx] == '.') 
                parserState = FRACT_PART;
            else
                return true;               
        }
        else if(parserState == FRACT_PART)
        {
            if(text[idx] >= '0' && text[idx] <= '9')
            {
                fracPart = fracPart + (text[idx] - '0')*fraction;
                fraction *= 0.1;
            }
            else
                return true;               
        }
    }

    // Return result with sign
    value = sign * (intPart+fracPart);    

    return false;
}



bool parseInt(String text, int &value)
{
   return parseInt(text.c_str(), value);
}

bool parseInt(const char* text, int& value)
{
    int sign = 1;
    int idx = 0;
    int newValue = 0;

    value=0;

    // init value
    newValue = 0;

    // check for neg sign
    if (text[idx] == '-') 
    {
        sign = -1;
        idx++;
        // if just on neg sign, no numbers.
        if(text[idx] == '\0')
            return true;
    }

    for (; text[idx] != '\0'; idx++)
    {
        if(text[idx] >= '0' && text[idx] <= '9')
           newValue = newValue * 10 + (text[idx] - '0');
        else
          return true;               
    }

    // Return result with sign
    value = sign * newValue;    

    return false;
}