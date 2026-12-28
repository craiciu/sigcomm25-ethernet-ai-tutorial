#ifndef SIGCOMM_LB
#define SIGCOMM_LB

#include "uec_mp.h"

/*
 * Best-of-2 ("power of two choices") packet spraying.
 *
 * For every packet, sample two random entropy values (EVs) and send on the
 * one whose most recent congestion signal (ECN echo or trim NACK) is older.
 * EVs that have never reported congestion all tie at time 0, so on a healthy
 * network this behaves like random spraying.
 */
class SigcommLoadBalancing : public UecMultipath {
public:
    SigcommLoadBalancing(uint16_t no_of_paths, bool debug);
    void processEv(uint16_t path_id, PathFeedback feedback) override;
    uint16_t nextEntropy(uint64_t seq_sent, uint64_t cur_cwnd_in_pkts) override;
    void set_debug_tag(string debug_tag) override;
private:
    uint16_t _no_of_paths;                   // must be a power of 2 (same rule as the other balancers)
    uint16_t _path_random;                   // random upper bits of the EV, fixed per connection
    vector<simtime_picosec> _last_congested; // per EV index: time of the last ECN/NACK, 0 = never
    uint64_t _picked_first;                  // debug: times the first candidate won (incl. ties)
    uint64_t _picked_second;                 // debug: times the second candidate was strictly cooler
};

#endif
