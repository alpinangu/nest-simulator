/*
 *  interact_cont_in_proxy.h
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

#ifndef INTERACT_CONT_IN_PROXY_H
#define INTERACT_CONT_IN_PROXY_H

// Generated includes:
#include "config.h"

#ifdef HAVE_NEST_INTERACT

// C includes:
#include <mpi.h>

// C++ includes:
#include <vector>

// External includes:
#include <nest_interact.h>

// Includes from nestkernel:
#include "device_node.h"
#include "nest_types.h"


namespace nest
{
void register_interact_cont_in_proxy( const std::string& name );

/* BeginUserDocs: device, NEST Interact

Short description
+++++++++++++++++

A device which receives continuous data from NEST Interact

Description
+++++++++++

A ``interact_cont_in_proxy`` can be used to receive continuous data from
remote NEST Interact applications in NEST.

It uses the NEST Interact library to receive the data from other applications.
The ``interact_cont_in_proxy`` represents a complete port to which NEST Interact can
connect and send data. The interact_cont_in_proxy can queried using
GetStatus to retrieve the messages.

This model is only available if NEST was compiled with NEST Interact.

Parameters
++++++++++

The following properties are available in the status Dictionary:

=========== ======= ========================================================
 port_name  string  The name of the NEST Interact input port to listen to (default:
                    cont_in)
 port_width integer The width of the NEST Interact input port
 data       list    The data received on the port
 published  boolean A bool indicating if the port has been already published
                    with NEST Interact
=========== ======= ========================================================

The parameter port_name can be set using SetStatus.

See also
++++++++

interact_event_out_proxy, interact_event_in_proxy, interact_message_in_proxy

Examples using this model
+++++++++++++++++++++++++

.. listexamples:: interact_cont_in_proxy

EndUserDocs */

class interact_cont_in_proxy : public DeviceNode
{

public:
  interact_cont_in_proxy();
  interact_cont_in_proxy( const interact_cont_in_proxy& );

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

    void get( Dictionary& ) const;                  //!< Store current values in Dictionary
    void set( const Dictionary&, State_&, Node* );  //!< Set values from Dictionary
  };

  // ------------------------------------------------------------

  struct State_
  {
    bool published_;  //!< indicates whether this node has been published already
                      //!< with NEST Interact
    int port_width_;  //!< the width of the NEST Interact port

    State_();  //!< Sets default state value

    void get( Dictionary& ) const;  //!< Store current values in Dictionary
    //! Set values from Dictionary
    void set( const Dictionary&, const Parameters_& );
  };

  // ------------------------------------------------------------

  struct Buffers_
  {
    std::vector< double > data_;  //!< The buffer for incoming data
  };

  // ------------------------------------------------------------

  struct Variables_
  {
    nest_interact::ContInputPort* MP_;  //!< The NEST Interact cont port for input of data
  };

  // ------------------------------------------------------------

  Parameters_ P_;
  State_ S_;
  Buffers_ B_;
  Variables_ V_;
};

}  // namespace

#endif

#endif /* #ifndef INTERACT_CONT_IN_PROXY_H */
