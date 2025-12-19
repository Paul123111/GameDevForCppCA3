#ifndef CMAKESFMLPROJECT_ATTACKSTATE_H
#define CMAKESFMLPROJECT_ATTACKSTATE_H
#include "unit_state.h"


class RangedAttackState : public UnitState {
public:
    const UnitState* update(const double& dt, UnitComponent* unit) const override;
};

class MeleeAttackState : public UnitState {
public:
    const UnitState* update(const double& dt, UnitComponent* unit) const override;
};

#endif //CMAKESFMLPROJECT_ATTACKSTATE_H