#include <omnetpp.h>
using namespace omnetpp;

class Pc : public cSimpleModule
{
  private:
    int seqNum = 0;
    int expectedSeq = 0;
    bool waitingForAck = false;
    cMessage* timeoutEvent = nullptr;
    simtime_t timeout;
    bool isSender = false;

    int sentPacketCount = 0;
    int maxPackets = 100; // Set maximum packets to send per sender

  public:
    Pc() { timeoutEvent = nullptr; }
    virtual ~Pc() { cancelAndDelete(timeoutEvent); }

  protected:
    virtual void initialize() override {
        timeout = par("timeout").doubleValue();
        if (hasPar("maxPackets")) {
            maxPackets = par("maxPackets").intValue();
        }
        // Identify sender nodes by name
        if (strcmp(getName(), "s1") == 0 || strcmp(getName(), "s2") == 0) {
            isSender = true;
            scheduleAt(simTime(), new cMessage("StartSend"));
        }
        timeoutEvent = new cMessage("Timeout");
    }

    virtual void handleMessage(cMessage *msg) override {
        if (msg == timeoutEvent) {
            if (isSender && waitingForAck) {
                EV << getName() << ": Timeout, retransmitting seq=" << seqNum << endl;
                if (gateSize("out") > 0 && gate("out", 0)->isConnected())
                    send(createPacket(seqNum), "out", 0);
                scheduleAt(simTime() + timeout, timeoutEvent);
            }
        }
        else if (strcmp(msg->getName(), "StartSend") == 0) {
            if (isSender && sentPacketCount < maxPackets) {
                waitingForAck = true;
                EV << getName() << ": First send, seq=" << seqNum << endl;
                if (gateSize("out") > 0 && gate("out", 0)->isConnected())
                    send(createPacket(seqNum), "out", 0);
                sentPacketCount++;
                scheduleAt(simTime() + timeout, timeoutEvent);
            }
        }
        else if (msg->arrivedOn("in", 0)) {
            cPacket *pkt = check_and_cast<cPacket*>(msg);
            int receivedSeq = pkt->par("seqNum").longValue();
            bool isAck = pkt->par("isAck").boolValue();
            if (isSender && isAck && waitingForAck && receivedSeq == seqNum) {
                cancelEvent(timeoutEvent);
                waitingForAck = false;
                seqNum++;
                EV << getName() << ": ACK received for seq=" << receivedSeq << endl;
                delete pkt;
                // Send next packet if limit not reached
                if (sentPacketCount < maxPackets) {
                    waitingForAck = true;
                    if (gateSize("out") > 0 && gate("out", 0)->isConnected())
                        send(createPacket(seqNum), "out", 0);
                    sentPacketCount++;
                    scheduleAt(simTime() + timeout, timeoutEvent);
                }
            } else if (!isAck) {
                cPacket *ack = new cPacket("ACK");
                ack->addPar("seqNum") = receivedSeq;
                ack->addPar("isAck") = true;
                if (gateSize("out") > 0 && gate("out", 0)->isConnected())
                    send(ack, "out", 0);
                else
                    delete ack;
                if (receivedSeq == expectedSeq) {
                    EV << getName() << ": Valid pkt, seq=" << receivedSeq << endl;
                    expectedSeq++;
                } else {
                    EV << getName() << ": Duplicate pkt, seq=" << receivedSeq << endl;
                }
                delete pkt;
            }
        }
    }

    cPacket* createPacket(int seq) {
        cPacket *pkt = new cPacket("DATA");
        pkt->addPar("seqNum") = seq;
        pkt->addPar("isAck") = false;
        pkt->setByteLength(100);  // Set payload length to 100 bytes
        return pkt;
    }
};

Define_Module(Pc);
