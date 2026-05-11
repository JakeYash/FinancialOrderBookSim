#include "order.h"
#include "queue.h"
#include <iostream>

int main()
{
 std::cout << "Test for queue and order implementations.\n";
 Order o(Buy,10,100); 
 o.printOrder();
 Queue q;
 q.enQ(o);
 q.enQ(o);
 q.enQ(o);
 q.enQ(o);
 q.enQ(o);
 q.enQ(o);
 q.deQ();
 q.deQ();
 Order a(Sell, 15, 95);
 Queue k;
 k.enQ(a);
 k.enQ(a);
 k.printQ();
 q.printQ();
 std::cout << (k < q) << "\n";
 return 0;
}

