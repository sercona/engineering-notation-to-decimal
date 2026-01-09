/*
   lw_eng_to_decimal.h

   (c) 2023-2024 linux-works labs
*/

#ifndef _LW_ENG_TO_DECIMAL_H_
#define _LW_ENG_TO_DECIMAL_H_


#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define true 1
#define false 0


class lw_EngToDecimal {

  public:
    // vars


    // methods
    lw_EngToDecimal(void);  // ctor

    // our only public function
    char *convert(int mant, int exp);


  private:
    // vars
    char _out_s[32];
    int  _mant;
    int  _exp;

    // methods
    void _shift_right(void);
    void _shift_left(void);

};


#endif // _LW_ENG_TO_DECIMAL_H_

// end lw_eng_to_decimal.h
