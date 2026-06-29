#ifndef AGVLCDPAGE_H
#define AGVLCDPAGE_H

#include "agv_config.h"
#include <map>
#include <string>


class LCDPage
{

private:
    uint8_t m_numOfRows;
    uint8_t m_numOfCols;

    char **m_rowText; // Array von C-Strings (Zeilen)

public:
    LCDPage();

    LCDPage(int numOfRows, int numOfCols);
    ~LCDPage();

    void setHeaderText(const char *text);
    AGV_Status setText(int row, int col, const char *text);
    AGV_Status setChar(int row, int col, char newChar);
    AGV_Status  setInt(int row, int col, long number, int numOfFields);
    AGV_Status  setDouble(int row, int col, double number, int numOfFields,int floatPrec);


    AGV_Status clearLine(int row);
    AGV_Status clearPage();

    int getNumOfRows();
    int getNumOfCols();

    void copyLineTextToBuffer(char *lineBuffer, int rowIdx);
};

#endif
