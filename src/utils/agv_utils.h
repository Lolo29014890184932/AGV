#ifndef __AGV_UTILS_H
	#define __AGV_UTILS_H


#define pow2(x) ((x)*(x))


#define XOR(a, b) a ? !b : b


#define MIN(a,b) (((a)<(b))?(a):(b))
#define MAX(a,b) (((a)>(b))?(a):(b))


bool parseDouble(String value, double &result);
bool parseDouble(const char* text, double &value);
bool parseInt(String text, int &value);
bool parseInt(const char* text, int& value);

void seedRandomGenerator();
void generateRandomApiKey(char *apiKey,int length);
String generateRandomApiKey(int length);
String __getRandomHostname();

int   __strSubStringCopy(const char src[],char dest[], int startIdx, int charsToCopy);
int   __strLen(const char str[]);
int   __strCopy(char src[],char dest[]);



#endif
