/***********************************************************************************\
* (c) Copyright 1998-2026 CERN for the benefit of the LHCb and ATLAS collaborations *
*                                                                                   *
* This software is distributed under the terms of the Apache version 2 licence,     *
* copied verbatim in the file "LICENSE".                                            *
*                                                                                   *
* In applying this licence, CERN does not waive the privileges and immunities       *
* granted to it by virtue of its status as an Intergovernmental Organization        *
* or submit itself to any jurisdiction.                                             *
\***********************************************************************************/
#pragma once

#include <GaudiKernel/DataObjID.h>
#include <GaudiKernel/IInterface.h>
#include <string>

/**@class IHiveWhiteBoard IHiveWhiteBoard.h GaudiKernel/IHiveWhiteBoard.h
 *
 *  @author  Pere Mato
 *  @author  Danilo Piparo
 *  @version 1.0
 */
class GAUDI_API IHiveWhiteBoard : public extend_interfaces<IInterface> {
public:
  /// InterfaceID
  DeclareInterfaceID( IHiveWhiteBoard, 2, 0 );

  /** Activate an given 'slot' for all subsequent calls within the
   * same thread id.
   *
   * @param  partition     [IN]     Partition number (event slot)   *
   * @return Status code indicating failure or success.
   */
  virtual StatusCode selectStore( size_t partitionIndex ) = 0;

  /** Clear an given 'slot'.
   *
   * @param  partition     [IN]     Partition number (event slot)   *
   * @return Status code indicating failure or success.
   */
  virtual StatusCode clearStore( size_t partitionIndex ) = 0;

  /** Set the number of 'slots'.
   *
   * @param  partition     [IN]     Partition number (event slot)   *
   * @return Status code indicating failure or success.
   */
  virtual StatusCode setNumberOfStores( size_t slots ) = 0;

  /** Get the number of 'slots'.
   *
   * @return Number of event stores allocated in the whiteboard
   */
  virtual size_t getNumberOfStores() const = 0;

  /** Check if a data object exists in store.
   *  TODO: remove the method ASA a cross-experiment
   *        event data store interface emerges
   *
   * @return  boolean
   */
  virtual bool exists( const DataObjID& ) = 0;

  /** Allocate a store partition for new event
   *
   * @param     evtnumber     [IN]     Event number
   * @return Partition number (npos to indicate an error).
   */
  virtual size_t allocateStore( int evtnumber ) = 0;

  /** Free a store partition
   *
   * @param     partition     [IN]     Partition number
   * @return Status code indicating failure or success.
   */
  virtual StatusCode freeStore( size_t partitionIndex ) = 0;

  /** Get the partition number corresponding to a given event
   *
   * @param     evtnumber     [IN]     Event number
   * @return    Partition number (npos to indicate an error).
   */
  virtual size_t getPartitionNumber( int eventnumber ) const = 0;

  /** Get the number of free slots at the time of the call.
   *  This does not reserve a slot: another allocator may consume it before
   *  the caller invokes allocateStore(), which can therefore still return npos.
   */
  virtual size_t freeSlots() = 0;
};
