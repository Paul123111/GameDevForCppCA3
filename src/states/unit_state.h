#ifndef CMAKESFMLPROJECT_UNITSTATE_H
#define CMAKESFMLPROJECT_UNITSTATE_H

class UnitComponent;

class UnitState {
public:
    virtual ~UnitState() = default;
    virtual const UnitState* update(const double& dt, UnitComponent* unit) const = 0;
};

#endif //CMAKESFMLPROJECT_UNITSTATE_H