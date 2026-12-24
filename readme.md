# Low-Level Software Development Kit

This is for Windows. I compile mostly with clang-cl and will not be going out of my way to make it support any other compilers.

Make sure you specify which Windows version you are using if you decide to use the Windows types defined in llsdk. The way you do it is by just `#define LLSDK_26H2` or whatever. Make sure to put the define before the include.
```cpp
#define LLSDK_26H2
#include <llsdk.hpp>

arch::cr3 i_beat_my_wife(const win::eprocess* process)
{
    return process->pcb.directory_table_base;
}
```

### The future of LLSDK
This project is permanently a work in progress, and I might end up removing the whole win folder since it's prolly gonna be a pain in my ass to maintain and expand. However things like intrinsics and msr shit I will probably just expand on in the future. I would also like to eventually do things like stealing uefi structures from other repos, maybe smm structures, who knows. I have zero integrity as a human being and am willing to steal other peoples work, and if they are lucky I will credit them.

### Credits
- Hunter who made CrossWDK which I've stolen a bunch of shit from for this project
- [Vergilius Project](https://www.vergiliusproject.com)