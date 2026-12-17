// SPDX-FileCopyrightText: 1998 CERN for the benefit of the LHCb and ATLAS collaborations
// SPDX-License-Identifier: Apache-2.0
#include <GaudiKernel/ContainedObject.h>
#include <GaudiKernel/DataObject.h>
#include <GaudiKernel/GaudiException.h>
#include <GaudiKernel/IDataProviderSvc.h>
#include <GaudiKernel/IRegistry.h>
#include <GaudiKernel/LinkManager.h>
#include <GaudiKernel/ObjectContainerBase.h>
#include <GaudiKernel/SmartRefBase.h>
#include <GaudiKernel/StreamBuffer.h>

typedef ObjectContainerBase _Container;

/// Setup smart reference
void SmartRefBase::set( DataObject* pObj, long hint_id, long link_id ) {
  setData( pObj );
  m_hintID = hint_id;
  m_linkID = link_id;
}

/// Load on demand: ContainedObject type references
const ContainedObject* SmartRefBase::accessData( const ContainedObject* ) const {
  if ( m_hintID != StreamBuffer::INVALID && m_linkID != StreamBuffer::INVALID ) {
    const _Container* cnt = dynamic_cast<const _Container*>( accessData( static_cast<const DataObject*>( nullptr ) ) );
    if ( cnt ) return cnt->containedObject( m_linkID );
  }
  return nullptr;
}

const DataObject* SmartRefBase::source() const {
  auto* object = data();
  if ( !object && m_contd ) {
    object = m_contd->parent();
    if ( object ) setData( object );
  }
  return object;
}

/// Load on demand: DataObject type references
const DataObject* SmartRefBase::accessData( const DataObject* ) const {
  const auto* source = this->source();
  if ( m_hintID == StreamBuffer::INVALID || !source ) return nullptr;
  const auto* mgr = source->linkMgr();
  if ( !mgr ) return nullptr;
  const auto* link = mgr->link( m_hintID );
  if ( !link ) return nullptr;
  if ( const auto* target = link->object(); target ) return target;

  auto*       registry = source->registry();
  auto*       dataSvc  = registry ? registry->dataSvc() : nullptr;
  DataObject* target   = nullptr;
  if ( dataSvc && dataSvc->retrieveObject( link->path(), target ).isSuccess() ) return link->cacheObject( target );
  return link->object();
}

// Extended equality check
bool SmartRefBase::isEqualEx( const DataObject* pObj, const SmartRefBase& c ) const {
  if ( c.m_hintID != StreamBuffer::INVALID && pObj ) {
    const auto* source = c.data();
    if ( source ) {
      const auto* mgr = source->linkMgr();
      if ( mgr ) {
        const LinkManager::Link* link = mgr->link( c.m_hintID );
        if ( link ) {
          IRegistry* pReg = pObj->registry();
          return pReg && link->path() == pReg->identifier();
        }
      }
    }
  }
  return false;
}

// Extended equality check
bool SmartRefBase::isEqualEx( const ContainedObject* pObj, const SmartRefBase& c ) const {
  return isEqualEx( pObj->parent(), c ) && pObj->index() == c.m_linkID;
}

const std::string& SmartRefBase::path() const {
  static const std::string s_empty_string{};
  const auto*              source = this->source();
  if ( m_hintID != StreamBuffer::INVALID && source ) {
    const auto* mgr = source->linkMgr();
    if ( mgr ) {
      const LinkManager::Link* link = mgr->link( m_hintID );
      if ( link ) return link->path();
    }
  }
  return s_empty_string;
}
