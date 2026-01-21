#include "Huntech26a2.h"

StatusType Huntech::add_squad(int squadId) {
    if (squadId<=0)
        return StatusType::INVALID_INPUT;
    try {
        bool flagInsert1=m_hunterGroups.insert(make_shared<hunterGroup>(squadId));
        if (!flagInsert1) {
            return StatusType::FAILURE;
        }
        bool flagInsert2=m_sortedGroups.insert(make_shared<SortedGroups>(0,squadId));
        if (!flagInsert2) {
           if (!m_hunterGroups.removeNode(m_hunterGroups.find(hunterGroup(squadId))))
               return StatusType::FAILURE;
        }
    }
    catch(const bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}
StatusType Huntech::remove_squad(int squadId) {
    if (squadId<=0)
        return StatusType::INVALID_INPUT;
    NodeTree<hunterGroup> * temp=m_hunterGroups.find(hunterGroup(squadId));
    if (temp==nullptr)
        return StatusType::FAILURE;
    NodeTree<SortedGroups> * tempSorted=m_sortedGroups.find(SortedGroups(temp->data->getAura(),squadId));
    if (tempSorted==nullptr)
        return StatusType::FAILURE;
    if (!(temp->data->getRoot()==nullptr)) {
        temp->data->getRoot()->setIsAlive(false);
    }
    try{
        if(!m_hunterGroups.removeNode(temp) || !m_sortedGroups.removeNode(tempSorted))
            return StatusType::FAILURE;
    }catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}
//uncomplete
StatusType Huntech::add_hunter(int hunterId,
                               int squadId,
                               const NenAbility &nenType,
                               int aura,
                               int fightsHad) {
    //insert the player
    if (hunterId<=0 || squadId<=0 ||!nenType.isValid()||fightsHad<0 || aura<0)
        return StatusType::INVALID_INPUT;
    NodeTree<hunterGroup> * group=m_hunterGroups.find(hunterGroup(squadId));
    if (group==nullptr)
        return StatusType::FAILURE;
    try {
        if (!m_hunters.insert(make_shared<Hunter>(nenType,aura,hunterId,fightsHad)))
            return StatusType::FAILURE;
    }catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    //search the player
    shared_ptr<Hunter>hunter=m_hunters.search(Hunter(nenType,aura,hunterId,fightsHad));
    int pastAura = group->data->getAura();
    //insert the player to the group
    if (!group->data->addHunter(hunter))
        return StatusType::FAILURE;
    //update the SortedRank tree
    try {
        if (changeTheGroup(squadId,pastAura)==false)
            return StatusType::FAILURE;
    }catch (const std::bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }
    return StatusType::SUCCESS;
}

output_t<int> Huntech::squad_duel(int squadId1, int squadId2) {
    if (squadId1<=0 || squadId2<=0 || squadId1==squadId2)
        return StatusType::INVALID_INPUT;
    NodeTree<hunterGroup> * group1=m_hunterGroups.find(hunterGroup(squadId1));
    NodeTree<hunterGroup> * group2=m_hunterGroups.find(hunterGroup(squadId2));
    if (group1==nullptr || group2==nullptr || group1->data->getSize()==0 || group2->data->getSize()==0
        ||group1->data->getSize()== false || group2->data->getSize()== false)
        return StatusType::FAILURE;
    //calucs for group 1;
    int powGroup1=group1->data->getAura()+group1->data->getExp();
    int powGroup2=group2->data->getAura()+group2->data->getExp();
    NenAbility groupNenAbility1=group1->data->getNenAbility();
    NenAbility groupNenAbility2=group2->data->getNenAbility();
    group1->data->getRoot()->setHunterFight(group1->data->getRoot()->getHunterFight()+1);
    group2->data->getRoot()->setHunterFight(group2->data->getRoot()->getHunterFight()+1);
    int pastAuragroup1=group1->data->getAura();
    int pastAuragroup2=group2->data->getAura();
    int returnedNumber=0;
    if (powGroup1!=powGroup2) {
        if (powGroup1>powGroup2) {
            group1->data->setExp(group1->data->getExp()+3);
            returnedNumber= 1;
        }
        else {
            group2->data->setExp(group2->data->getExp()+3);
            returnedNumber=3;
        }
    }
    else {
        if (groupNenAbility1>groupNenAbility2) {
            group1->data->setExp(group1->data->getExp()+3);
            returnedNumber= 2;
        }if (groupNenAbility2>groupNenAbility1) {
            group2->data->setExp(group2->data->getExp()+3);
            returnedNumber= 4;
        }
    }

    try {
        if (returnedNumber==1 || returnedNumber==3) {
            if (changeTheGroup(squadId1,pastAuragroup1)==false)
                return StatusType::FAILURE;
        }
        else {
            if (returnedNumber==2 || returnedNumber==4) {
                if (changeTheGroup(squadId2,pastAuragroup2)==false)
                    return StatusType::FAILURE;
            }
            else {
                group1->data->setExp(group1->data->getExp()+1);
                group2->data->setExp(group2->data->getExp()+1);
                if (changeTheGroup(squadId1,pastAuragroup1)==false ||changeTheGroup(squadId2,pastAuragroup2)==false)
                    return StatusType::FAILURE;
            }
        }
    }
    catch (const bad_alloc& e) {
        return StatusType::ALLOCATION_ERROR;
    }

    return returnedNumber;
}

output_t<int> Huntech::get_hunter_fights_number(int hunterId) {
    if (hunterId<=0)
        return StatusType::INVALID_INPUT;
    shared_ptr<Hunter>hunter=m_hunters.search(Hunter(NenAbility(),0,hunterId,0));
    if (hunter==nullptr)
        return StatusType::FAILURE;
    return hunter->getHunterFight();
}

output_t<int> Huntech::get_squad_experience(int squadId) {
    if (squadId<=0)
        return StatusType::INVALID_INPUT;
    NodeTree<hunterGroup> * group=m_hunterGroups.find(hunterGroup(squadId));
    if (group==nullptr)
        return StatusType::FAILURE;
    return group->data->getExp();
}

output_t<int> Huntech::get_ith_collective_aura_squad(int i) {
    if (i<1 ||m_sortedGroups.root==nullptr || i>m_sortedGroups.root->size || m_sortedGroups.root->size == 0)
        return StatusType::FAILURE;
    return m_sortedGroups.getDatabyRank(i-1)->data->getGroupId();
}

output_t<NenAbility> Huntech::get_partial_nen_ability(int hunterId) {
    if (hunterId<=0)
        return StatusType::INVALID_INPUT;
    shared_ptr<Hunter>hunter=m_hunters.search(Hunter(NenAbility(),0,hunterId,0));
    if (hunter==nullptr || hunter->getAlive()==false)
        return StatusType::FAILURE;
    return hunter->get_partial_nen_ability();
}

StatusType Huntech::force_join(int forcingSquadId, int forcedSquadId) {
    if (forcingSquadId<0 || forcedSquadId<0 || forcingSquadId==forcedSquadId)
        return StatusType::INVALID_INPUT;
    NodeTree<hunterGroup> * group1=m_hunterGroups.find(hunterGroup(forcingSquadId));
    NodeTree<hunterGroup> * group2=m_hunterGroups.find(hunterGroup(forcedSquadId));
    if (group1==nullptr || group2==nullptr)
        return StatusType::FAILURE;
    int pastAuraGroup1=group1->data->getAura();
    int pastAuraGroup2=group2->data->getAura();
    NodeTree<SortedGroups> * group2Sorted=m_sortedGroups.find(SortedGroups(pastAuraGroup2,forcedSquadId));
    int powGroup1=group1->data->getAura()+group1->data->getExp()+group1->data->getNenAbility().getEffectiveNenAbility();
    int powGroup2=group2->data->getAura()+group2->data->getExp()+group2->data->getNenAbility().getEffectiveNenAbility();
    if (powGroup1>powGroup2) {
        group1->data->merge(group2->data);
        try {
            bool flag2=m_sortedGroups.removeNode(group2Sorted);
            bool flag=changeTheGroup(forcingSquadId,pastAuraGroup1);
            if (m_hunterGroups.removeNode(group2)==true && flag==true && flag2==true)
                return StatusType::SUCCESS;
            else
                return StatusType::FAILURE;
        }catch (bad_alloc &e) {
            return StatusType::ALLOCATION_ERROR;
        }
    }
    return StatusType::FAILURE;
}

bool Huntech::changeTheGroup(int squadId,int aura) {
    NodeTree<hunterGroup> * group=m_hunterGroups.find(hunterGroup(squadId));
        if (m_sortedGroups.removeNode(m_sortedGroups.find(SortedGroups(aura,squadId)))==false)
            return false;
        if (m_sortedGroups.insert(make_shared<SortedGroups>(group->data->getAura(),squadId))==false) {
            return false;
        }
    return true;
}