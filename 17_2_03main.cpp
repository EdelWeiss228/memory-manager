#include <stdio.h>
#include <iostream>
#include "os_mem.h"
using namespace std;
    
int main()
{
    memory_manager_t mm;
    setup_memory_manager(&mm);
    mm.create(228, 0);
    mm.alloc(10);
    mm.alloc(1488);
    mm.alloc(200);
    mm.free(mem_handle_t(0,1));
    mm.destroy();

    mm.create(0,0);
    mm.create(10,0);
    mm.destroy();
    mm.destroy();
    return 0;
}