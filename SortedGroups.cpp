#include "SortedGroups.h"
int SortedGroups::getAuraGroup() const {
    return m_auraGroup;
}
int SortedGroups::getGroupId() const {
    return m_groupId;
}
bool SortedGroups::operator==(const SortedGroups &other) const {
    if (other.m_groupId == m_groupId)
        return true;
    return false;
}
bool SortedGroups::operator>(const SortedGroups &other) const {
    if (m_auraGroup>other.m_auraGroup ||(m_auraGroup==other.m_auraGroup && m_groupId>other.m_groupId))
        return true;
    return false;
}
bool SortedGroups::operator<(const SortedGroups &other) const {
    if (*this>other || *this==other)
        return false;
    return true;
}



