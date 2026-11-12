/*
 *  interact_rate_in_proxy.h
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

#ifndef INTERACT_RATE_IN_PROXY_H
#define INTERACT_RATE_IN_PROXY_H

// Generated includes:
#include "config.h"

#ifdef HAVE_NEST_INTERACT

// C++ includes:
#include <vector>

// External includes:
#include <nest_interact.h>

// Includes from nestkernel:
#include "device_node.h"
#include "nest_types.h"
#include "node.h"


/* BeginUserDocs: device, rate, NEST Interact

Short description
+++++++++++++++++

A device which receives rate data from NEST Interact

Description
+++++++++++

A ``interact_rate_in_proxy`` can be used to receive rate data from
remote NEST Interact applications in NEST.

It uses the NEST Interact library to receive the data from other applications.
The ``interact_rate_in_proxy`` represents a complete port to which NEST Interact can
connect and send data. The ``interact_rate_in_proxy`` can be queried using
``GetStatus`` to retrieve the messages.

Parameters
++++++++++

The following properties are available in the status Dictionary:

========== ===================================================================
port_name  The name of the NEST Interact input port to listen to (default: rate_in)
port_width The width of the NEST Interact input port
data       The data received on the port as vector of doubles
published  A bool indicating if the port has been already published with NEST Interact
========== ===================================================================

The parameter port_name can be set using SetStatus.

Examples
++++++++

/interact_rate_in_proxy Create /mcip Set
10 Simulate
mcip GetStatus /data get /gaze_directions Set

Availability: Only when compiled with NEST Interact

See also
++++++++

interact_rate_out_proxy, interact_cont_in_proxy

Examples using this model
+++++++++++++++++++++++++

.. listexamples:: interact_rate_in_proxy

EndUserDocs*/

namespace nest
{
void register_interact_rate_in_proxy( const std::string& name );

/**
 * Emit rate at times received from another application via a
 * NEST Interact port.
 */
class interact_rate_in_proxy : public DeviceNode
{

public:
  interact_rate_in_proxy();
  interact_rate_in_proxy( const interact_rate_in_proxy& );

  bool
  has_proxies() const
  {
    return false;
  }
  bool
  one_node_per_process() const
  {
    return true;
  }

  /**
   * Import sets of overloaded virtual functions.
   * @see Technical Issues / Virtual Functions: Overriding, Overloading, and
   * Hiding
   */
  using Node::handle;
  using Node::handles_test_event;

  void handle( InstantaneousRateConnectionEvent& );

  void get_status( Dictionary& ) const;
  void set_status( const Dictionary& );

  using Node::sends_secondary_event;
  void
  sends_secondary_event( InstantaneousRateConnectionEvent& )
  {
  }
  void
  sends_secondary_event( DelayedRateConnectionEvent& )
  {
  }

private:
  void init_buffers_();
  void pre_run_hook();

  void update( Time const&, const long, const long );

  // ------------------------------------------------------------

  struct State_;

  struct Parameters_
  {
    std::string port_name_;  //!< the name of NEST Interact port to connect to
    long channel_;           //!< the NEST Interact channel of the port

    Parameters_();  //!< Sets default parameter values

    void get( Dictionary& ) const;           //!< Store current values in Dictionary
    void set( const Dictionary&, State_& );  //!< Set values from Dictionary
  };

  // ------------------------------------------------------------

  struct State_
  {
    bool registered_;  //!< indicates whether this node has been published already
                       //!< with NEST Interact

    State_();  //!< Sets default state value

    void get( Dictionary& ) const;  //!< Store current values in Dictionary
    //! Set values from Dictionary
    void set( const Dictionary&, const Parameters_& );
  };

  // ------------------------------------------------------------

  struct Buffers_
  {
    double data_;
  };

  // ------------------------------------------------------------

  struct Variables_
  {
  };

  // ------------------------------------------------------------

  Parameters_ P_;
  State_ S_;
  Buffers_ B_;
  Variables_ V_;
};

}  // namespace

#endif

#endif /* #ifndef INTERACT_RATE_IN_PROXY_H */
