#include "queue.h"
#include <iostream>
#include "money.h"

/* Simple default constructor, initializes everything with default 
values */

Queue::Queue()
{
 front = nullptr; end = nullptr; len = 0; price = 0; oType = OrderType::Default;
}


/* Destructor clears the queue and sets ptrs to nullptr */

Queue::~Queue()
{
 while (front)
 {
  this->deQ();
 }
 front = nullptr; end = nullptr;
}


/* Copy constructor */

Queue::Queue(const Queue& q)
{
 len = q.len; price = q.price; oType = q.oType;
 front = nullptr; end = nullptr;
 QN* curr = q.front; 
 while (curr)
 {
  this->enQ(curr->content);
  curr = curr -> aNext;
 }
}


/*Copy Assignment*/

Queue& Queue::operator=(const Queue& q)
{
 if (&q != this)
 {
  len = q.len; price = q.price; oType = q.oType;
  front = nullptr; end = nullptr;
  QN* curr = q.front; 
  while (curr)
  {
   this->enQ(curr->content);
   curr = curr -> aNext;
  }
 }
 return *this;
}


/* Move Constructor */

Queue::Queue(Queue&& q)
{
 len = q.len; price = q.price; oType = q.oType;
 front = q.front; end = q.end;
 q.front = nullptr; q.end = nullptr;
}


/* Move Assignment */

Queue& Queue::operator=(Queue&& q)
{
 if (&q != this)
 {
  len = q.len; price = q.price; oType = q.oType;
  front = q.front; end = q.end;
  q.front = nullptr; q.end = nullptr;
 }
 return *this; 
}


/* Getter for the price that all the orders in the queue are
 and quick check if queue is empty */

long Queue::getPrice() const { return price; }

int Queue::isEmpty() const
{
 if (!(front) && !(end)) {return 1;}
 else {return 0;}
}


/* Enqueue, adds to the end of the queue,
 if empty adds to end but sets front and end
 = to only element. */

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

/* deQueue, pops from the front and returns value.
 if the length is 1, then it pops
 and sets all to nullptr. Within
 the function of this project, it
 will never be dequeued when empty,
 but I wanted to still cover it and had no proper
 sentinel value so used std::optional */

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


/* A function that peeks at the front
 and returns a pointer to it. Maybe dangerous if
 used in other contexts, though worked very well for
 this case and wanted to show ability with ptrs */

Order* Queue::top()
{
 if (front == nullptr) { return nullptr; }
 else { return &(front->content); }
}


/* comparison operator, based on price, 
important for std::map functionality */

int Queue::operator<(const Queue& c) const
{
 if (front == nullptr) { return 1; }
 if (c.front == nullptr) {return 0; }
 if (price < c.price) { return 1;}
 return 0;
}


/* prints the queue, assumes price same for whole queue */

void Queue::printQ() const
{
 QN* runner = front;
 std::cout << "A queue of " << len 
 << " order(s) at price " << centsToDollars(price) 
 << " and quantity(ies):";
 
 while (runner)
 {
  std::cout << "  " << (runner->content).getQuant();
  runner = runner -> aPrev;
 }
 std::cout << ".\n";
}


