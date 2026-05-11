
#ifndef QUEUE
#define QUEUE
#include "order.h"
#include <optional>

struct QN{
public:
 QN* aNext;
 QN* aPrev;
 Order content;
};

class Queue{
private:
 QN* front;
 QN* end;
 long len;
 long price;
 OrderType oType;

public:
 Queue();
 void enQ(const Order&);
 std::optional<Order> deQ();
 Order* top();
 int operator<(const Queue&) const;
 void printQ() const;
 long getPrice() const;
};

#endif
