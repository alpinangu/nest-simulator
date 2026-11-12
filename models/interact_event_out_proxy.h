/*
 *  interact_event_out_proxy.h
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

#ifndef INTERACT_EVENT_OUT_PROXY_H
#define INTERACT_EVENT_OUT_PROXY_H

// Generated includes:
#include "config.h"

#ifdef HAVE_NEST_INTERACT

// C++ includes:
#include <vector>

// External includes:
#include <nest_interact.h>

// Includes from nestkernel:
#include "device_node.h"
#include "event.h"
#include "exceptions.h"
#include "nest_types.h"

namespace nest
{
void register_interact_event_out_proxy( const std::string& name );

/* BeginUserDocs: device, NEST Interact, spike

Short description
+++++++++++++++++

Device to forward spikes to remote applications using NEST Interact

Description
+++++++++++

A ``interact_event_out_proxy`` is used to send spikes to a remote application that
also uses NEST Interact.

The ``interact_event_out_proxy`` represents a complete NEST Interact event output
port. The channel on the port to which a source node forwards its
events is determined during connection setup by using the parameter
``interact_channel`` of the connection. The name of the port is set via
SetStatus (see Parameters section below).

This model is only available if NEST was compiled with NEST Interact.

Parameters
++++++++++

The following properties are available in the status Dictionary:

=========== ======= ========================================================
 port_name  string  The name of the NEST Interact output_port to forward events to
                    (default: event_out)
 port_width integer The width of the NEST Interact input port
 published  boolean A bool indicating if the port has been already published
                    with NEST Interact
=========== ======= ========================================================

The parameter port_name can be set using SetStatus.

See also
++++++++

interact_event_in_proxy, interact_cont_in_proxy, interact_message_in_proxy

Examples using this model
+++++++++++++++++++++++++

.. listexamples:: interact_event_out_proxy

EndUserDocs */

class interact_event_out_proxy : public DeviceNode
{

public:
  interact_event_out_proxy();
  interact_event_out_proxy( const interact_event_out_proxy& );
  ~interact_event_out_proxy();

  bool
  has_proxies() const
  {
    return false;
  }
  bool
  local_receiver() const
  {
    return true;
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

  void handle( SpikeEvent& );

  size_t handles_test_event( SpikeEvent&, size_t );

  void get_status( Dictionary& ) const;
  void set_status( const Dictionary& );

private:
  void init_buffers_();
  void pre_run_hook();

  void
  update( Time const&, const long, const long )
  {
  }

  // ------------------------------------------------------------

  struct State_;

  struct Parameters_
  {
    std::string port_name_;  //!< the name of NEST Interact port to connect to

    Parameters_();  //!< Sets default parameter values

    void get( Dictionary& ) const;           //!< Store current values in Dictionary
    void set( const Dictionary&, State_& );  //!< Set values from Dictionary
  };

  // ------------------------------------------------------------

  struct State_
  {
    bool published_;  //!< indicates whether this node has been published already
                      //!< with NEST Interact
    int port_width_;  //!< the width of the NEST Interact port

    State_();  //!< Sets default state value

    void get( Dictionary& ) const;  //!< Store current values in Dictionary
    //!< Set values from Dictionary
    void set( const Dictionary&, const Parameters_& );
  };

  // ------------------------------------------------------------

  struct Variables_
  {
    nest_interact::EventOutputPort* MP_;  //!< The NEST Interact event port for output of spikes
    std::vector< nest_interact::GlobalIndex > index_map_;
    nest_interact::PermutationIndex* interact_perm_ind_;  //!< The permutation index needed
                                                          //!< to map the ports of NEST Interact.
  };

  // ------------------------------------------------------------

  Parameters_ P_;
  State_ S_;
  Variables_ V_;
};

inline size_t
interact_event_out_proxy::handles_test_event( SpikeEvent&, size_t receptor_type )
{
  // receptor_type i is mapped to channel i of the NEST Interact port so we
  // have to generate the index map here, that assigns the channel
  // number to the local index of this connection the local index
  // equals the number of connection

  if ( not S_.published_ )
  {
    V_.index_map_.push_back( static_cast< int >( receptor_type ) );
  }
  else
  {
    throw InteractPortAlreadyPublished( get_name(), P_.port_name_ );
  }

  return receptor_type;
}

}  // namespace

#endif /* HAVE_NEST_INTERACT */

#endif
