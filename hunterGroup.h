#pragma once
#include <memory>
#include "wet2util.h"
#include "Hunter.h"
using namespace std;
class hunterGroup {
  int m_id;
  int m_groupExp;
  int m_groupAura;
  int m_size;
  shared_ptr<Hunter> m_root;
  NenAbility m_nenAbilitysum;
  
  public:
  explicit hunterGroup(int id):m_id(id),m_groupExp(0),m_groupAura(0),m_size(0),m_root(nullptr),
  m_nenAbilitysum(NenAbility ()){}
  ~hunterGroup()=default;
  void setParent(shared_ptr<Hunter> root);
  bool addHunter(shared_ptr<Hunter> hunter);
  int getAura() const;
  int getExp() const;
  bool merge(shared_ptr<hunterGroup> other);
  bool operator==(const hunterGroup& other) const;
  bool operator>(const hunterGroup& other) const;
  bool operator<(const hunterGroup& other) const;
  int getSize() const;
  bool getSit() const;
  NenAbility getNenAbility() const;
  void setExp(int exp);
  shared_ptr<Hunter> getRoot() const;
};