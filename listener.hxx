//
// Created by 吴 歆韵 on 2026/12/4.
//

#ifndef DESKTOP_PET_CXX_LISTENER_HXX
#define DESKTOP_PET_CXX_LISTENER_HXX

#include <thread>

class Listener {
    std::thread listener_thread;
public:
    Listener();
    ~Listener();
};




#endif //DESKTOP_PET_CXX_LISTENER_HXX
