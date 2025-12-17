#ifndef CMAKESFMLPROJECT_UNITSTATE_H
#define CMAKESFMLPROJECT_UNITSTATE_H

#include "../components/cmp_unit.h"

class UnitState {
public:
    virtual ~UnitState() = default;
    virtual UnitState* update(const double& dt, UnitComponent* unit) = 0;
};


#endif //CMAKESFMLPROJECT_UNITSTATE_H