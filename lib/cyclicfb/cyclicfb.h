#pragma once
#ifndef CYCLICFB
#define CYCLICFB
#include <string>

class CyclicFB {
    public:
        std::string name;
        bool error = false;
        virtual void CyclicLogic();
        virtual void Initialize();
};
#endif