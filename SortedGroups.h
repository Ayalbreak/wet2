#pragma once
class SortedGroups {
    int m_auraGroup;
    int m_groupId;
    public:
    SortedGroups(int auraGroup,int groupId):m_auraGroup(auraGroup),m_groupId(groupId){}
    int getAuraGroup() const;
    int getGroupId() const;
    bool operator>(const SortedGroups& other) const;
    bool operator==(const SortedGroups& other) const;
    bool operator<(const SortedGroups& other) const;
};