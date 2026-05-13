#include "stock.h"
#include <iostream>
#include "money.h"


/* comparison operator for functionality with std::set.
 logic largely irrelevant, as will not be using it for
 the ordering aspect, but ordering by ticker allows
 for easier searching  */

int Stock::operator<(const Stock& s) const
{
 if (ticker < s.ticker) { return 1; }
 return 0;
}


/* getters for ticker, price,  */

std::string Stock::getTicker() const { return ticker; }
long Stock::getPrice() const { return price; }


/* Constructor given ticker */

Stock::Stock(std::string t)
{
 ticker = t;
 price = 0;
}


/* Insertion function, assumes the incoming order is a buy,
  and also assumes it didnt match with anything on input.
  Same for insertSell but sell instead of buy of course. */

void Stock::insertBuy(const Order& o)
{
 long p = o.getPrice();
 if (buyMap.contains(p))
 {  
  buyMap[p].enQ(o);
 }
 else 
 {
  buyMap[p] = Queue();
  buyMap[p].enQ(o);
 }
}

void Stock::insertSell(const Order& o)
{
 long p = o.getPrice();
 if (sellMap.contains(p))
 {  
  sellMap[p].enQ(o);
 }
 else 
 {
  sellMap[p] = Queue();
  sellMap[p].enQ(o);
 }
}


/* The engine of this entire project, checks an incoming order
  (assumed buy), and then if there are no possible matching sells,
  it simply calls the insertion. But if there are, it takes the best
  price and the oldest order at that price, matches with it, and does
  so continuously if necessary */

void Stock::BuyOrder(Order& o)
{

 if (sellMap.empty()) 
 {
  insertBuy(o);
  return; 
 }

 if (sellMap.begin() -> first > o.getPrice())
 {
  insertBuy(o);
  return;
 }

 else if (sellMap.begin() -> first <= o.getPrice())
 {
  std::map<long, Queue>::iterator it = sellMap.begin();
  while (!(sellMap.empty()) && it -> first <= o.getPrice())
  {
   Order* sO = (it -> second).top();
   match(o, *(sO));
   price = sO->getPrice(); 
  
   if (sO->getQuant() == 0) 
   { 
    (it -> second).deQ();
    sO = nullptr;
    if ((it->second).isEmpty()) 
    { 
     sellMap.erase(it); 
    }
   }
  
   if (o.getQuant() == 0)
   {
    return;
   }
  
   it = sellMap.begin();
  }

  insertBuy(o);
 }
}


/* The engine of this project, but from the sell side.
   If there are no possible matching buys, it simply inserts.
   If there are possible matching buys, it takes the max price buy
   and the newest order at that price */

void Stock::SellOrder(Order& o)
{

 if (buyMap.empty()) 
 {
  insertSell(o);
  return; 
 }

 if ( (std::prev(buyMap.end())) -> first < o.getPrice())
 {
  insertSell(o);
  return;
 }

 else if ( (std::prev(buyMap.end())) -> first >= o.getPrice())
 { 
  std::map<long, Queue>::iterator it = std::prev(buyMap.end());
  while (!(buyMap.empty()) && it->first >= o.getPrice())
  {
   Order* sO = it->second.top();
   match(o, *(sO));
   price = sO->getPrice();

   if (sO->getQuant() == 0) 
   { 
    (it->second).deQ();
    sO = nullptr;
    if ((it->second).isEmpty()) 
    { 
     buyMap.erase(it); 
    }
   }

   if (o.getQuant() == 0)
   {
    return;
   }

   it = std::prev(buyMap.end());
  }
  insertSell(o);
 }
}

void Stock::printStock() const
{
 std::cout << "The stock has ticker " << ticker;

 if (price == 0) { std::cout << " and no latest price.\n"; }
 else { std::cout << " and latest price " << centsToDollars(price) << "\n"; }

 std::cout << "--------\n";
 std::cout << "Buy Orders:\n";

 //const iterator for non mutator
 std::map<long,Queue>::const_iterator i = buyMap.begin(); 
 
 while ( i != buyMap.end())
 {
  (i->second).printQ();
  ++i;
 }

 std::cout << "--------\n";
 std::cout << "Sell Orders:\n";
 std::map<long,Queue>::const_iterator k = sellMap.begin();
 while (k != sellMap.end())
 {
  (k->second).printQ();
  ++k;
 }

 std::cout << "--------\n";

}

