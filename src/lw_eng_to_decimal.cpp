/*
   lw_eng_to_decimal.cpp

   (c) 2023-2024 linux-works labs
*/


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "lw_eng_to_decimal.h"



//
// ctor
//

lw_EngToDecimal::lw_EngToDecimal (void)
{
  _mant = 0;
  _exp = 0;

  memset(_out_s, 0, 32);
    
  return;
}


//
// shift the decimal place (the dot) in the left direction
// this routine uses its own static buffer and returns that
// to the user
//
void lw_EngToDecimal::_shift_left (void)
{
  char out_buf[32];
  int out_ptr = 0;
  char mant_s[32];
  int r_ptr;
  int minus=false;
  int dot_interior;
  

  // get a string version of the mantissa
  sprintf(mant_s, "%d", _mant);
  r_ptr = strlen(mant_s)-1;         // get an index to the right-most char position

  
  //
  // if there's a minus; save it's state, and also, *remove* that char from the stream
  //
  while (r_ptr >= 0) {
    char ch = mant_s[r_ptr];     // read each char from the input buffer

    // if its a '-' char, mark the minus flag, but ALSO omit this '-' from the stream
    //  (we'll add it in the right place, later on)
    if (ch == '-') {
      minus = true;
    } else {
      out_buf[out_ptr++] = mant_s[r_ptr];
    }
    
    r_ptr--;
  }

  
  //
  // this is the case where the dot goes outside the group of existing digits.
  //  add all the 0's you need (if any)
  //

  int len = strlen(mant_s);  // get count of digits and exclude a minus sign from this count
  if (minus) {
    len--;
  }

  
  //
  // based on the length of the existing string (could be from 1 to 5 digits)
  //  we decide if this is a 'dot goes in the interior' case
  //  or if we just need to append a bunch of zeros and a dot.
  //
  // ideally, we'd want to pre-pend zero chars since we are 'left shifting' a decimal place
  //  but its easier to append; and then reverse the whole string in a final step.
  //
  int abs_exp = abs(_exp);        // strip the minus sign, if any
  if (abs_exp > len) {
    dot_interior = false;
    
    for (int i=1; i < (abs_exp - len + 1); i++) {
      out_buf[out_ptr++] = '0'; 
    }

    // simple case: just add the dot after adding those zeros
    out_buf[out_ptr++] = '.';

  } else {
    // dont add zeros; just reposition the 'dot' (ie, add the dot in the right place, later on)
    dot_interior = true;
  }

  // all cases; handle the minus sign
  if (minus) {
    out_buf[out_ptr++] = '-';
  }
  
  // close the temp buffer
  out_buf[out_ptr] = '\0';  // term


  //
  // we now have the digits and the minus sign (if any) in proper REVERSED order along with any leading zeros.
  // we may also have an 'embedded' dot already in this string (where we did not need to append zeros).
  // reverse this string and add the dot if there wasn't already one.
  //
  
  int s = strlen(out_buf)-1;
  int t = 0;
  for (int i=s; i>= 0; i--) {
    if (dot_interior) {
      if (i == abs_exp-1) {  // check if this is where the dot goes
	_out_s[t++] = '.';
      }	
    }
    _out_s[t++] = out_buf[i];
  }

  _out_s[t]= '\0';   // close the buffer
}




//
// shift the decimal place (the dot) in the right direction
// this routine uses its own static buffer and returns that
// to the user
//
void lw_EngToDecimal::_shift_right (void)
{
  sprintf(_out_s, "%d", _mant);
  
  for (int i=0; i < _exp; i++) {
    strcat(_out_s, "0");
  }
 
  strcat(_out_s, ".");  // finally, the trailing dot
}





//
// PUBLIC API function
//

char *lw_EngToDecimal::convert (int mant, int exp)
{
#ifdef TEST_MAIN_DEBUG
  printf("convert: exp=%d mant=%d\n", exp, mant);
#endif

  // copy to private storage
  _mant = mant;
  _exp = exp;

  memset(_out_s, 0, 32);

  // shift left or right, based on sign of exponent
  if (_exp >= 0) {
    _shift_right();
  } else {
    _shift_left();
  }

  return _out_s;
}




#ifdef TEST_MAIN
int main (int argc, char *argv[])
{
  // get p1 and p2 from user on cli
  int mant = atoi(argv[1]);
  int exp  = atoi(argv[2]);

  // instance of the converter class
  lw_EngToDecimal eng;

  // convert the user's data and print it
  char *res = eng.convert(mant, exp);
  printf("%s\n", res);

  exit(0);
}
#endif

// end lw_eng_to_decimal.cpp
