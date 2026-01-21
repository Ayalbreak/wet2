#include "Hunter.h"
bool Hunter::operator==(int id) const {
    if (id==m_HunterId)
        return true;
    return false;
}
int Hunter::getAura() const {
    return m_aura;
}
int Hunter::getHunterId() const {
    return m_HunterId;
}
NenAbility Hunter::getNenAbilityGroup(){
    return m_NenAbilityGroup;
}
NenAbility Hunter::get_partial_nen_ability() {
    if (m_ParentHunter==nullptr)
        return m_NenAbility;
    pathCompression();
    return m_NenAbility+m_NenAbilityGroup;
}
NenAbility Hunter::getNen() const {
    return m_NenAbility;
}

shared_ptr<Hunter> Hunter::findRoot_aux(shared_ptr<Hunter> parent, int & sum,NenAbility & sumNenAbility)const {
    if (parent->m_ParentHunter==nullptr) {
        return parent;
    }
    sum += parent->m_hunterFight;
    sumNenAbility+=parent->m_NenAbilityGroup;
    return findRoot_aux(parent->m_ParentHunter,sum,sumNenAbility);
}
void Hunter::pathCompression() {
    int sumFights=0;
    NenAbility sumGroupNen;
    shared_ptr<Hunter> tempRoot=findRoot_aux(m_ParentHunter,sumFights,sumGroupNen);
    shared_ptr<Hunter> temp=m_ParentHunter;
    m_ParentHunter=tempRoot;
    m_hunterFight+=sumFights;
    m_NenAbilityGroup+=sumGroupNen;
    while(temp->m_ParentHunter!=nullptr) {
        sumGroupNen-=temp->m_NenAbilityGroup;
        sumFights-=temp->m_hunterFight;
        temp->m_hunterFight+=sumFights;
        temp->m_NenAbilityGroup+=sumGroupNen;
        shared_ptr<Hunter> tempParent=temp->getParentHunter();
        temp->m_ParentHunter=tempRoot;
        temp=tempParent;
    }
}

int Hunter::getHunterFight()  {
    if (m_ParentHunter==nullptr)
        return m_hunterFight;
    pathCompression();
    return m_hunterFight+m_ParentHunter->m_hunterFight;
}
int Hunter::getOnlyHunterFight() const {
    return m_hunterFight;
}

void Hunter::setHunterFight(int hunterFight) {
    m_hunterFight = hunterFight;
}
shared_ptr<Hunter> Hunter::getParentHunter() const {
    return m_ParentHunter;
}
void Hunter::setParentHunter(shared_ptr<Hunter> hunter) {
    m_ParentHunter = move(hunter);
}
void Hunter::setNenAbilityGroup(NenAbility NenAbilityGroup) {
    m_NenAbilityGroup = NenAbilityGroup;
}
bool Hunter::getAlive()  {
    if (m_ParentHunter==nullptr) {
        return IsAlive;
    }
    pathCompression();
    IsAlive =m_ParentHunter->IsAlive;
    return IsAlive;
}
void Hunter::setIsAlive(bool isAlive) {
    IsAlive = isAlive;
}











