#include "order.h"
#include <iostream>
#include "money.h"

/* Default Constructor, default invalid values */

Order::Order()
{
 oType = OrderType::Default; 
 quantity = 0; price = 0;
}


/* Constructor with params */

Order::Order(OrderType o, long q, long p)
{
 oType = o; quantity = q; price = p;
}


/* Helper for enum class, just gives strings */

std::string to_String(OrderType o)
{
 switch(o) {
  case OrderType::Buy: return "Buy";
  case OrderType::Sell: return "Sell";
  default: return "Unknown";
 }
}

/* Getters */
OrderType Order::getOType() const
{
 return oType;
}
long Order::getPrice() const
{
 return price;
}
long Order::getQuant() const { return quantity; }

/* Prints the Order */

void Order::printOrder() const
{ 
 std::cout << to_String(oType) << " order for " 
 << quantity << " shares at " << centsToDollars(price);
}


/* Core of matching function, assumes the prices match and reduces quantities accordingly */

void match(Order& b, Order& s)
{
 if (b.quantity > s.quantity) { b.quantity -= s.quantity; s.quantity = 0; }
 else { s.quantity -= b.quantity; b.quantity = 0; }
}

