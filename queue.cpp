#include "queue.h"
#include <iostream>

Queue::Queue()
: front{nullptr}, end{nullptr}, len{0}, price{0}, oType{OrderType::Buy}
{ }

long Queue::getPrice() const { return price; }

void Queue::enQ(const Order& c)
{
 if (front == nullptr && end == nullptr)
 {
  QN* aNE = new QN;
  aNE -> content = c;
  aNE -> aNext = end;
  aNE -> aPrev = nullptr;
  end = aNE;
  front = aNE;
  len += 1;
  price = c.getPrice();
  oType = c.getOType();
 }
 else
 {
  QN* aNE = new QN;
  aNE -> content = c;
  aNE -> aNext = end;
  aNE -> aPrev = nullptr;
  end -> aPrev = aNE;
  end = aNE;
  len += 1;  
 }
}

std::optional<Order> Queue::deQ()
{
 if (len == 1)
 {
  Order cont = front -> content;
  delete front; //if len is 1 front and end point to same place
  front = nullptr; end = nullptr;
  len -= 1;
  price = 0;
  return cont;
 }
 else if (len == 0)
 {
  price = 0;
  return std::nullopt;
 }
 else
 {
  Order cont = front -> content;
  QN* prev = front -> aPrev;
  delete front;
  front = prev;
  front -> aNext = nullptr;
  len -= 1;
  return cont;
 }
}

Order* Queue::top()
{
 if (front == nullptr) { return nullptr; }
 else { return &(front->content); }
}

int Queue::operator<(const Queue& c) const
{
 if (front == nullptr) { return 1; }
 if (c.front == nullptr) {return 0; }
 if (price < c.price) { return 1;}
 return 0;
}

void Queue::printQ() const
{
 long i = 1;
 QN* runner = front;
 std::cout << "A queue of " << len << " orders.\n";
 while (runner)
 {
  std::cout << i << "th order: ";
  (runner->content).printOrder();
  runner = runner -> aPrev;
  i += 1;
 }
}
