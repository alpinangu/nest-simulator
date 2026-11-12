/*
 *  nest_interact_rate_in_handler.h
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

#ifndef NEST_INTERACT_RATE_IN_HANDLER
#define NEST_INTERACT_RATE_IN_HANDLER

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
 * RateIn handler for all events of a NEST Interact port received on this process.
 */
class InteractRateInHandler
{
public:
  InteractRateInHandler();
  InteractRateInHandler( std::string portname );

  virtual ~InteractRateInHandler();

  /**
   * Register a new node to a specific channel on this port.
   */
  void register_channel( int channel, Node* mp );

  /**
   * Publish the NEST Interact port.
   *
   * This method has to be called once before the first simulation to
   * tell NEST Interact which channels lie on which processor.
   */
  void publish_port();

  /**
   * This function is called by the scheduler and delivers the queued
   * events to the target interact_in_proxies.
   */
  void update( Time const&, const long, const long );

private:
  nest_interact::ContInputPort* MP_;  //!< The NEST Interact rate port for input of data
  std::vector< double > data_;        //!< The buffer for incoming data

  bool published_;
  std::string port_name_;

  int port_width_;  //!< the width of the NEST Interact port
  //! Maps channel number to interact_rate_in_proxy
  std::vector< Node* > channelmap_;
};

}  // namespace nest

#endif /* #ifdef HAVE_NEST_INTERACT */

#endif /* #ifndef NEST_INTERACT_RATE_IN_HANDLER */
