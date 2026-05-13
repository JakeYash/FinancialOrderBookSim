#ifndef MONEY
#define MONEY
#include <string>

/* simply converts cents to dollars for easy printing
 it is inline to avoid ODR as its a hellper to be
 included in multiple places */

inline std::string centsToDollars(long cents)
{
 long dollars = cents / 100;
 long change = cents % 100;

 std::string changeS;

 if (change > 10) { changeS = std::to_string(change); }
 else { changeS = "0" + std::to_string(change); }

 return "$" + std::to_string(dollars) + "." + changeS;
}
#endif
