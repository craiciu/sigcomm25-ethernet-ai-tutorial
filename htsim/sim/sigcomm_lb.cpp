#include "sigcomm_lb.h"

#include <cassert>
#include <iostream>

SigcommLoadBalancing::SigcommLoadBalancing(uint16_t no_of_paths, bool debug)
    : UecMultipath(debug),
      _no_of_paths(no_of_paths),
      _last_congested(no_of_paths, 0),
      _picked_first(0),
      _picked_second(0) {
   
    assert(_no_of_paths > 0 && (_no_of_paths & (_no_of_paths - 1)) == 0);

    _path_random = rand() % 0xffff;  
    if (_debug)
        cout << "Multipath BestOf2 _no_of_paths " << _no_of_paths
             << " _path_random " << _path_random << endl;
}

void SigcommLoadBalancing::set_debug_tag(string debug_tag) {
    _debug_tag = debug_tag;
}

void SigcommLoadBalancing::processEv(uint16_t path_id, PathFeedback feedback) {
    if (feedback == PATH_TIMEOUT)
        return;

    
    if (feedback == PATH_GOOD)
        return;

    
    uint16_t idx = path_id & (_no_of_paths - 1);
    _last_congested[idx] = EventList::getTheEventList().now();

    if (_debug)
        cout << _debug_tag << " BestOf2 congestion on ev " << idx
             << (feedback == PATH_NACK ? " (nack)" : " (ecn)")
             << " at " << timeAsUs(_last_congested[idx]) << endl;
}

uint16_t SigcommLoadBalancing::nextEntropy(uint64_t seq_sent, uint64_t cur_cwnd_in_pkts) {
    uint16_t mask = _no_of_paths - 1;

    
    uint16_t a = rand() & mask;
    uint16_t b = rand() & mask;

    uint16_t idx = a;
    if (_last_congested[b] < _last_congested[a]) {
        idx = b;
        _picked_second++;
    } else {
        _picked_first++;
    }
    
    return idx | (_path_random & ~mask);
}
