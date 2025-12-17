#ifndef CMAKESFMLPROJECT_COMMAND_STATE_H
#define CMAKESFMLPROJECT_COMMAND_STATE_H
#include "unit_state.h"


class CommandState : public UnitState {
public:
    UnitState* update(const double& dt, UnitComponent* unit) override;
};


#endif //CMAKESFMLPROJECT_COMMAND_STATE_H