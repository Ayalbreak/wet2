#pragma once
#include <memory>
#include<wet2util.h>
using namespace std;
class Hunter {
    shared_ptr<NenAbility> hunter;
    int aura;
    int HuntertId;
    int NenAbilityGroup;
    shared_ptr<Hunter>ParentHunter;
    int hunterFight;
    public:
    Hunter();
    ~Hunter();
    int getHunterFight() const ;
    int getAura() const;
    int getNenAbilityGroup() const;
    int getHunterId() const;
};

