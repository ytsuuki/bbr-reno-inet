//
// Copyright (C) 2026
//
// SPDX-License-Identifier: LGPL-3.0-or-later
//

#include "TcpPacedReno.h"

#include <algorithm>

#include "inet/transportlayer/tcp/Tcp.h"

namespace inet {
namespace tcp {

Register_Class(TcpPacedReno);

TcpPacedReno::TcpPacedReno() : TcpPacedFamily(),
    state((TcpTahoeRenoFamilyStateVariables *&)TcpAlgorithm::state)
{
}

void TcpPacedReno::updateSsthresh()
{
    // RFC 2581, page 4: ssthresh = max(FlightSize / 2, 2*SMSS), where
    // FlightSize is the actual amount of outstanding data.
    const uint32_t flight_size = state->snd_max - state->snd_una;
    state->ssthresh = std::max(flight_size / 2, 2 * state->snd_mss);

    conn->emit(ssthreshSignal, state->ssthresh);
}

void TcpPacedReno::rackLossDetected()
{
    // Blend (TLP+RACK approximation): only enter RACK recovery when there is
    // enough SACK evidence (partial loss). For full-window / tail loss (few
    // SACKed bytes, typical at 1 BDP) let the lost packets wait for RTO like
    // classic Reno, so Reno stays weak at small buffers while RACK still
    // flattens the queue-filling behaviour at medium buffers.
    if (state->sackedBytes < state->dupthresh * state->snd_mss)
        return;

    // Classic Reno halves cwnd on loss; the paced path only rewrites cwnd, so
    // mirror that here via ssthresh before entering recovery.
    updateSsthresh();
    TcpPacedFamily::rackLossDetected();
}

void TcpPacedReno::processRexmitTimer(TcpEventCode& event)
{
    TcpPacedFamily::processRexmitTimer(event);
    if (event == TCP_E_ABORT)
        return;

    updateSsthresh();
    // RFC 2581: after an RTO, begin slow start with cwnd = 1 SMSS.
    state->snd_cwnd = state->snd_mss;
    state->afterRto = true;
    conn->emit(cwndSignal, state->snd_cwnd);

    dynamic_cast<TcpPacedConnection *>(conn)->cancelPaceTimer();
    sendData(false);
}

void TcpPacedReno::receivedDataAck(uint32_t firstSeqAcked)
{
    TcpTahoeRenoFamily::receivedDataAck(firstSeqAcked);

    // Recovery exit: all data up to the recovery point has been acked.
    if (state->lossRecovery && state->sack_enabled) {
        if (seqGE(state->snd_una, state->recoveryPoint)) {
            state->lossRecovery = false;
        }
    }

    // Slow start / congestion avoidance (only outside loss recovery; during
    // recovery the paced path manages cwnd via the pipe/PRR accounting).
    if (!state->lossRecovery) {
        if (state->snd_cwnd < state->ssthresh) {
            state->snd_cwnd += state->snd_mss;
        }
        else {
            uint32_t incr = state->snd_mss * state->snd_mss / state->snd_cwnd;
            if (incr == 0)
                incr = 1;
            state->snd_cwnd += incr;
        }

        conn->emit(cwndSignal, state->snd_cwnd);
        conn->emit(ssthreshSignal, state->ssthresh);
    }

    sendData(false);
}

void TcpPacedReno::receivedDuplicateAck()
{
    TcpTahoeRenoFamily::receivedDuplicateAck();

    // RACK (in TcpPacedConnection) handles loss detection and recovery entry;
    // no classic dupack inflation here.
    sendData(false);
}

} // namespace tcp
} // namespace inet
