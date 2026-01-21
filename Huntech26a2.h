#pragma once
#include"Dynamic_array.h"
#include "AVL.h"
#include "Hunter.h"
#include "hunterGroup.h"
#include "SortedGroups.h"
#include "wet2util.h"
using namespace std;

class Huntech {
    Dynamic_array m_hunters;
    AVL<hunterGroup> m_hunterGroups;
    AVL<SortedGroups> m_sortedGroups;
    bool changeTheGroup(int squadId,int aura);
public:
    // <DO-NOT-MODIFY> {

    Huntech():m_hunters(),m_hunterGroups(){};
    virtual ~Huntech()=default;

    StatusType add_squad(int squadId);
    StatusType remove_squad(int squadId);
    
    StatusType add_hunter(int hunterId,
                          int squadId,
                          const NenAbility &nenType,
                          int aura,
                          int fightsHad);

    output_t<int> squad_duel(int squadId1, int squadId2);

    output_t<int> get_hunter_fights_number(int hunterId);

    output_t<int> get_squad_experience(int squadId);

    output_t<int> get_ith_collective_aura_squad(int i);

    output_t<NenAbility> get_partial_nen_ability(int hunterId);

    StatusType force_join(int forcingSquadId, int forcedSquadId);

    // } </DO-NOT-MODIFY>
};
