#include <omnetpp.h>
using namespace omnetpp;

class RouterPlus : public cSimpleModule
{
  protected:
    virtual void handleMessage(cMessage *msg) override {
        int arrival = msg->getArrivalGate()->getIndex();
        send(msg, "out", arrival);
    }
};

Define_Module(RouterPlus);
