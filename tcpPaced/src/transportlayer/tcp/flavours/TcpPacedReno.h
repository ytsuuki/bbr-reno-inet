//
// A Reno congestion-control flavour that runs on the paced/RACK connection
// (TcpPacedConnection + TcpPacedFamily). Unlike the classic TcpReno (RFC 3517
// dupack/SACK recovery), this uses RACK loss detection and the paced recovery
// path, approximating a modern Linux "reno" sender (RACK + PRR + pacing).
// Used to test whether the q~85-134 valley and the 2 BDP gap come from the
// classic Reno scoreboard being too aggressive.
//

#ifndef TRANSPORTLAYER_TCP_FLAVOURS_TCPPACEDRENO_H_
#define TRANSPORTLAYER_TCP_FLAVOURS_TCPPACEDRENO_H_

#include "TcpPacedFamily.h"
#include "inet/transportlayer/tcp/flavours/TcpTahoeRenoFamily.h"

namespace inet {
namespace tcp {

class TcpPacedReno : public TcpPacedFamily
{
  protected:
    TcpTahoeRenoFamilyStateVariables *& state;

    virtual TcpStateVariables *createStateVariables() override
    {
        return new TcpTahoeRenoFamilyStateVariables();
    }

    // Modern Linux "reno" still uses PRR (proportional rate reduction) during
    // recovery, which is less bursty than classic RFC 3517 inflation.
    virtual bool usesPrrRecovery() const override { return true; }

    void updateSsthresh();

  public:
    TcpPacedReno();

    virtual void receivedDataAck(uint32_t firstSeqAcked) override;

    virtual void receivedDuplicateAck() override;

    virtual void rackLossDetected() override;

    virtual void processRexmitTimer(TcpEventCode& event) override;
};

} // namespace tcp
} // namespace inet

#endif
