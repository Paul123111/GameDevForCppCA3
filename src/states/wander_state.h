#ifndef CMAKESFMLPROJECT_WANDERSTATE_H
#define CMAKESFMLPROJECT_WANDERSTATE_H

#include "unit_state.h"
#include "../components/cmp_player_unit.h"

class WanderState : public UnitState {
public:
    const UnitState* update(const double& dt, UnitComponent* unit) const override;
};

class StillState : public UnitState {
public:
    const UnitState* update(const double& dt, UnitComponent* unit) const override;
};

class ExploreState : public UnitState {
public:
    const UnitState* update(const double& dt, UnitComponent* unit) const override;
};

#endif //CMAKESFMLPROJECT_WANDERSTATE_H