#include "order.h"
#include <iostream>
#include <string_view>

constexpr std::string_view to_String(OrderType o)
{
 switch(o) {
  case OrderType::Buy: return "Buy";
  case OrderType::Sell: return "Sell";
  default: return "Unknown";
 }
}

Order::Order(OrderType iorder, long iquantity, long iprice)
{
 oType = iorder; quantity = iquantity; price = iprice;
}

Order::Order(const Order& o)
{
 oType = o.oType; quantity = o.quantity; price = o.price;
}

Order& Order::operator=(const Order& o)
{
 if (this != &o)
 {
  oType = o.oType;
  quantity = o.quantity;
  price = o.price;
 }
 return *this;
}

OrderType Order::getOType() const
{
 return oType;
}

long Order::getPrice() const
{
 return price;
}

void Order::printOrder() const
{ 
 std::cout << to_String(oType) << " order for " << quantity << " shares at " << price << " cents.\n";
}


int buyFirstMatch(Order& b, Order& s)
{
 if (b.price < s.price) { return 0; }
 else
 {
  if (b.quantity > s.quantity) { b.quantity -= s.quantity; s.quantity = 0; return 1; }
  else { s.quantity -= b.quantity; s.quantity = 0; return 1; }
 }
}

int sellFirstMatch(Order& s, Order& b)
{
 if (b.price < s.price) { return 0; }
 else
 {
  if (b.quantity > s.quantity) { b.quantity -= s.quantity; s.quantity = 0; return 1; }
  else { s.quantity -= b.quantity; s.quantity = 0; return 1; }
 }
}
