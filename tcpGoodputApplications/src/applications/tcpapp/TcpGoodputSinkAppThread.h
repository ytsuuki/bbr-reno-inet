//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.
// 

#ifndef __TCPGOODPUTAPPLICATIONS_TCPGOODPUTSINKAPPTHREAD_H_
#define __TCPGOODPUTAPPLICATIONS_TCPGOODPUTSINKAPPTHREAD_H_

#include <inet/applications/tcpapp/TcpSinkApp.h>

using namespace omnetpp;
using namespace inet;


class TcpGoodputSinkAppThread : public TcpSinkAppThread
{
private:
    //Used to record throughput in result file
    simsignal_t goodputReceiverSignal;

    //Throughput expressed as a fraction of the configured link capacity,
    //so the share used in the paper's figure can be read straight from the
    //result file instead of being computed by hand.
    simsignal_t linkFractionSignal;
    double linkCapacity = 10e6;

    //Time the connection was established; the denominator of the cumulative
    //link fraction, so that its final value equals the exact run average.
    simtime_t establishedTime;

    //Optional analysis window. When analysisStart >= 0, the link fraction is
    //computed only from traffic that arrives after that time, which is what the
    //paper does (a 1000 s run analysed over its final 200 s).
    simtime_t analysisStart = -1;
    simtime_t windowStartTime = -1;
    long windowStartBytes = 0;

    //Used to pace throughput recording
    cMessage *goodputTimer;

    //Last point in time we calculated throughput
    //Initialised for the first time in established() rather than initialise();
    simtime_t lastGoodputTime;
    simtime_t oldlastGoodputTime;

    //the amount of bytes received up to the last time we calculated throughput
    long lastBytesReceived;
    long oldLastBytesReceived;

    double goodputInterval;

protected:
    virtual void initialize(int stage) override;
    virtual long computeGoodput(bool peerClosed);
    //Cumulative goodput divided by the link capacity since the connection opened.
    virtual double computeCumulativeFraction();
    virtual void established() override;

    //Althout the parent class provided a timerExpired API, there was an issue with ownership of the message when calling scheduleEvent() from hostmod.
    virtual void handleMessage(cMessage *message) override;
    virtual void peerClosed() override;

public:
    virtual ~TcpGoodputSinkAppThread();


};

#endif
