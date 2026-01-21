#pragma once
#include <memory>
#include "wet2util.h"
using namespace std;
class Hunter {
    shared_ptr<NenAbility> hunter;
    int m_aura;
    int m_HunterId;
    NenAbility m_NenAbilityGroup;
    shared_ptr<Hunter>m_ParentHunter;
    NenAbility m_NenAbility;
    int m_hunterFight;
    bool IsAlive;
    shared_ptr<Hunter>findRoot_aux(shared_ptr<Hunter> parent,int & sum,NenAbility & sumNenAbility) const;
    public:
    Hunter( const NenAbility &  newAbility,int aura,int hunterId,int hunterFight):m_aura(aura),m_HunterId(hunterId),m_NenAbilityGroup(NenAbility()),m_ParentHunter(nullptr),m_NenAbility(newAbility)
    ,m_hunterFight(hunterFight),IsAlive(true){};
    bool operator==(int id)const;
    bool getAlive();
    ~Hunter()=default;
    int getHunterFight()  ;
    int getAura() const;
    NenAbility getNenAbilityGroup();
    int getHunterId() const;
    void setHunterFight(int hunterFight);
    void setNenAbilityGroup(NenAbility NenAbilityGroup);
    shared_ptr<Hunter> getParentHunter() const;
    void setParentHunter(shared_ptr<Hunter> hunter);
    void pathCompression();
    NenAbility get_partial_nen_ability();
    NenAbility getNen()const;
    void setIsAlive(bool isAlive);
    int getOnlyHunterFight()const;
};

