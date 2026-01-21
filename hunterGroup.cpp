#include "hunterGroup.h"
bool hunterGroup::addHunter(std::shared_ptr<Hunter> hunter) {
    // delta ל-root = סכום הנן בקבוצה לפני הצייד
    if (m_root==nullptr) {
        m_root = hunter;
    }else {
        hunter->setParentHunter(m_root);
        hunter->setHunterFight(hunter->getOnlyHunterFight()-m_root->getHunterFight());
    }
    hunter->setNenAbilityGroup(m_nenAbilitysum);
    // עדכוני סכומים בקבוצה
    m_nenAbilitysum += hunter->getNen();
    m_groupAura     += hunter->getAura();
    m_size++;
    return true;
}
NenAbility hunterGroup::getNenAbility() const {
    return m_nenAbilitysum;
}
void hunterGroup::setParent(shared_ptr<Hunter> root) {
    m_root = root;
}

int hunterGroup::getAura() const {
    return m_groupAura;
}
int hunterGroup::getExp() const {
    return m_groupExp;
}
bool hunterGroup::merge(shared_ptr<hunterGroup> other) {
    if (other==nullptr || other->m_root == nullptr) return true;
    m_groupAura+=other->getAura();
    m_groupExp+=other->getExp();
    other->m_root->setHunterFight(other->m_root->getHunterFight()-m_root->getHunterFight());
    other->m_root->setParentHunter(m_root);
    other->m_root->setNenAbilityGroup(m_nenAbilitysum);

    m_nenAbilitysum+=other->m_nenAbilitysum;
    m_size+=other->m_size;
    return true;
}
bool hunterGroup::operator==(const hunterGroup &other) const {
    if (other.m_id==m_id) return true;
    return false;
}
bool hunterGroup::operator>(const hunterGroup& other) const  { return m_id > other.m_id; }
// ואם צריך גם <
bool hunterGroup::operator<(const hunterGroup& other) const  { return m_id < other.m_id; }

int hunterGroup::getSize() const {
    return m_size;
}

void hunterGroup::setExp(int exp) {
    m_groupExp = exp;
}
shared_ptr<Hunter> hunterGroup::getRoot() const {
    return m_root;
}


