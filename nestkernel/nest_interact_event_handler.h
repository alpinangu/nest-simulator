/*
 *  nest_interact_event_handler.h
 *
 *  This file is part of NEST.
 *
 *  Copyright (C) 2004 The NEST Initiative
 *
 *  NEST is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 2 of the License, or
 *  (at your option) any later version.
 *
 *  NEST is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with NEST.  If not, see <http://www.gnu.org/licenses/>.
 *
 */

#ifndef NEST_INTERACT_EVENT_HANDLER
#define NEST_INTERACT_EVENT_HANDLER

// Generated includes:
#include "config.h"

#ifdef HAVE_NEST_INTERACT

// C++ includes:
#include <nest_interact.h>
#include <queue>

// Includes from nestkernel:
#include "nest_types.h"
#include "node.h"


namespace nest
{

/**
 * Event handler for all events of a NEST Interact port received on this process.
 */
class InteractEventHandler : public nest_interact::EventHandlerGlobalIndex
{
public:
  InteractEventHandler();
  InteractEventHandler( std::string portname, double acceptable_latency, int max_buffered );

  virtual ~InteractEventHandler();

  /**
   * Register a new node to a specific channel on this port.
   */
  void register_channel( size_t channel, Node* mp );

  /**
   * Publish the NEST Interact port.
   *
   * This method has to be called once before the first simulation to
   * tell NEST Interact which channels lie on which processor.
   */
  void publish_port();

  /**
   * Called by NEST Interact from within tick() to deliver events to NEST.
   *
   * This function only queues the events. Delivery to the
   * targets takes place in update().
   */
  void operator()( double t, nest_interact::GlobalIndex channel );

  /**
   * This function is called by the scheduler and delivers the queued
   * events to the target interact_in_proxies.
   */
  void update( Time const&, const long, const long );

private:
  nest_interact::EventInputPort* interact_port_;
  nest_interact::PermutationIndex* interact_perm_ind_;
  bool published_;
  std::string portname_;
  //! Maps channel number to interact_event_in_proxy
  std::vector< Node* > channelmap_;
  //! Maps local index to global NEST Interact index (channel)
  std::vector< nest_interact::GlobalIndex > indexmap_;
  double acceptable_latency_;  //!< The acceptable latency of the port in ms
  int max_buffered_;

  /**
   * Buffers incoming spike events until they are due.
   *
   * The vector has one entry per channel. The priority queues used within the vector
   * implement min-heaps stored in vectors.
   */
  std::vector< std::priority_queue< double, std::vector< double >, std::greater< double > > > eventqueue_;
};

}  // namespace nest

#endif /* #ifdef HAVE_NEST_INTERACT */

#endif /* #ifndef NEST_INTERACT_EVENT_HANDLER */
