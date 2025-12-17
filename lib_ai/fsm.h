#ifndef CMAKESFMLPROJECT_FSM_H
#define CMAKESFMLPROJECT_FSM_H

class State {
private:
public:
    virtual void action() = 0;
    virtual ~State();
};


#endif //CMAKESFMLPROJECT_FSM_H