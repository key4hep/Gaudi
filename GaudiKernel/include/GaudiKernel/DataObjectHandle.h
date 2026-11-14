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

#include <GaudiKernel/AnyDataWrapper.h>
#include <GaudiKernel/DataObjectHandleBase.h>
#include <GaudiKernel/GaudiException.h>
#include <GaudiKernel/IDataHandleHolder.h>
#include <GaudiKernel/IProperty.h>
#include <GaudiKernel/IRegistry.h>
#include <GaudiKernel/NamedRange.h>
#include <GaudiKernel/ThreadLocalContext.h>
#include <type_traits>

//---------------------------------------------------------------------------
//
namespace details {
  template <typename T>
  using Converter_t = T ( * )( const DataObject* );

  template <typename Range, typename StorageType>
  Range make_range( const DataObject* obj ) {
    auto c = static_cast<const StorageType*>( obj );
    if ( !c ) return Range();
    using std::begin;
    using std::end;
    auto first  = begin( *c );
    auto last   = end( *c );
    auto _first = reinterpret_cast<typename Range::const_iterator*>( &first );
    auto _last  = reinterpret_cast<typename Range::const_iterator*>( &last );
    return Range( *_first, *_last );
  }

  template <typename ValueType, typename Range = Gaudi::Range_<typename ValueType::ConstVector>>
  Converter_t<Range> select_range_converter( const DataObject* obj ) {
    using Selection = typename ValueType::Selection;
    if ( dynamic_cast<const Selection*>( obj ) ) return &make_range<Range, Selection>;
    if ( dynamic_cast<const typename ValueType::Container*>( obj ) )
      return &make_range<Range, typename ValueType::Container>;
    return nullptr;
  }

  [[noreturn]] GAUDI_API void throwRangeConversionError( std::string_view key, const std::type_info& requested,
                                                         const DataObject& object );

  template <typename ValueType, typename Range>
  Range convert_range( const DataObject* object, Converter_t<Range>& converter, std::string_view key ) {
    if ( !converter ) {
      converter = select_range_converter<ValueType, Range>( object );
      if ( !converter ) throwRangeConversionError( key, typeid( ValueType ), *object );
    }
    return converter( object );
  }

  template <typename T>
  bool verifyType( const DataObject* dataObj ) {
    using Type = std::add_const_t<T>;
    assert( dataObj != nullptr );
    auto obj = dynamic_cast<Type*>( dataObj );
    bool ok  = ( obj != nullptr );
    if ( !ok ) {
      const auto* registry = dataObj->registry();
      throw GaudiException( "The type expected for " + registry->identifier() + " is " +
                                System::typeinfoName( typeid( Type ) ) +
                                " and is different from the one of the object in the store which is " +
                                System::typeinfoName( typeid( *dataObj ) ) + ".",
                            "Wrong DataObjectType", StatusCode::FAILURE );
    }
    assert( obj == static_cast<Type*>( dataObj ) );
    return ok;
  }

  template <Gaudi::DataHandle::Mode, typename T, typename U>
  struct Payload_helper {
    using type =
        std::conditional_t<std::is_base_of_v<DataObject, T> && std::is_same_v<T, U>, T,
                           std::conditional_t<std::is_same_v<T, U>, AnyDataWrapper<std::remove_const_t<T>>,
                                              AnyDataWithViewWrapper<std::remove_const_t<T>, std::remove_const_t<U>>>>;
  };
  template <typename T, typename U>
  struct Payload_helper<Gaudi::DataHandle::Reader, Gaudi::Range_<T>, U> {
    using type = Gaudi::Range_<T>;
  };
  template <typename T, typename U>
  struct Payload_helper<Gaudi::DataHandle::Reader, Gaudi::NamedRange_<T>, U> {
    using type = Gaudi::NamedRange_<T>;
  };
  template <typename T, typename U>
  struct Payload_helper<Gaudi::DataHandle::Reader, std::optional<Gaudi::NamedRange_<T>>, U> {
    using type = std::optional<Gaudi::NamedRange_<T>>;
  };

  template <typename T, std::size_t Extent, typename U>
  struct Payload_helper<Gaudi::DataHandle::Reader, std::span<const T, Extent>, U> {
    using type = std::span<const T, Extent>;
  };

  template <Gaudi::DataHandle::Mode mode, typename T, typename U = T>
  using Payload_t = typename Payload_helper<mode, T, U>::type;

  std::string replace_all( std::string str, std::string_view from, std::string_view to );
} // namespace details

//---------------------------------------------------------------------------

/** DataObjectHandle.h GaudiKernel/DataObjectHandle.h
 *
 * Templated Handle class for objects in the event store
 *
 * Inheritance: DataHandle->DataObjectHandleBase->DataObjectHandle<T>
 *
 * @author Charles Leggett
 * @date   2015-09-01
 */

//---------------------------------------------------------------------------

template <typename T>
class DataObjectHandle : public DataObjectHandleBase {
public:
  using DataObjectHandleBase::DataObjectHandleBase;

  /**
   * Retrieve object from transient data store
   */
  T* get( const EventContext& ctx ) const { return get( ctx, true ); }

  /**
   * Bypass check of existence of object in transient store
   * Only uses main location of the
   */
  T* getIfExists( const EventContext& ctx ) const { return get( ctx, false ); }

  /**
   * Check the existence of the object in the transient store
   */
  bool exist( const EventContext& ctx ) const { return get( ctx, false ) != nullptr; }

  /**
   * Register object in transient store
   */
  T* put( const EventContext& ctx, std::unique_ptr<T> object ) const;

  /**
   * Backward compatible versions relying on the thread local EventContext.
   * These overloads will be deprecated in a future release, migrate to the EventContext versions.
   */
  // TO BE DEPRECATED: use get( const EventContext& ) instead
  T* get() const { return get( Gaudi::Hive::currentContext() ); }
  // TO BE DEPRECATED: use getIfExists( const EventContext& ) instead
  T* getIfExists() const { return getIfExists( Gaudi::Hive::currentContext() ); }
  // TO BE DEPRECATED: use exist( const EventContext& ) instead
  bool exist() const { return exist( Gaudi::Hive::currentContext() ); }
  // TO BE DEPRECATED: getOrCreate was removed, use getIfExists( const EventContext& ) and put( const EventContext&,
  // std::unique_ptr<T> ) instead
  T* getOrCreate() const {
    const auto& ctx = Gaudi::Hive::currentContext();
    T*          obj = getIfExists( ctx );
    return obj ? obj : put( ctx, std::make_unique<T>() );
  }
  // TO BE DEPRECATED: use put( const EventContext&, std::unique_ptr<T> ) instead
  T* put( std::unique_ptr<T> object ) const { return put( Gaudi::Hive::currentContext(), std::move( object ) ); }

  std::string pythonRepr() const override {
    return ::details::replace_all( DataObjectHandleBase::pythonRepr(), default_type,
                                   System::typeinfoName( typeid( T ) ) );
  }

private:
  T* get( const EventContext& ctx, bool mustExist ) const;
};

//---------------------------------------------------------------------------
//
/**
 * Try to retrieve from the transient store. If the retrieval succeeds and
 * we are in a debug build, perform a dynamic cast to verify the type of the
 * object. In optimized builds the type check is skipped and a static cast is
 * used directly.
 */
template <typename T>
T* DataObjectHandle<T>::get( const EventContext& ctx, bool mustExist ) const {
  auto dataObj = fetch( ctx );
  if ( !dataObj ) {
    if ( mustExist ) { // Problems in getting from the store
      throw GaudiException( "Cannot retrieve \'" + objKey() + "\' from transient store.",
                            m_owner ? owner()->name() : "no owner", StatusCode::FAILURE );
    }
    return nullptr;
  }
#ifndef NDEBUG
  ::details::verifyType<T>( dataObj );
#endif
  return static_cast<T*>( dataObj );
}

//---------------------------------------------------------------------------
template <typename T>
T* DataObjectHandle<T>::put( const EventContext& ctx, std::unique_ptr<T> objectp ) const {
  assert( m_init );
  StatusCode sc = m_EDS->registerObject( ctx, objKey(), objectp.get() );
  if ( !sc.isSuccess() ) { throw GaudiException( "Error in put of " + objKey(), "DataObjectHandle<T>::put", sc ); }
  return objectp.release();
}

//---------------------------------------------------------------------------
/// specialization for Range_

template <typename T>
class DataObjectHandle<Gaudi::Range_<T>> : public DataObjectHandleBase {
public:
  using ValueType = std::remove_cv_t<std::remove_pointer_t<typename T::value_type>>;
  using Range     = Gaudi::Range_<typename ValueType::ConstVector>;

  using DataObjectHandleBase::DataObjectHandleBase;

  /**
   * Retrieve object from transient data store
   */
  Range get( const EventContext& ctx ) const;

  /**
   * Backward compatible version relying on the thread local EventContext.
   * This overload will be deprecated in a future release, migrate to the EventContext version.
   */
  // TO BE DEPRECATED: use get( const EventContext& ) instead
  Range get() const { return get( Gaudi::Hive::currentContext() ); }

  std::string pythonRepr() const override {
    return ::details::replace_all( DataObjectHandleBase::pythonRepr(), default_type,
                                   System::typeinfoName( typeid( Gaudi::Range_<T> ) ) );
  }

private:
  mutable ::details::Converter_t<Range> m_converter = nullptr;
};

template <typename ValueType>
auto DataObjectHandle<Gaudi::Range_<ValueType>>::get( const EventContext& ctx ) const -> Range {
  auto dataObj = fetch( ctx );
  if ( !dataObj ) {
    throw GaudiException( "Cannot retrieve \'" + objKey() + "\' from transient store.",
                          m_owner ? owner()->name() : "no owner", StatusCode::FAILURE );
  }
  return ::details::convert_range<ValueType>( dataObj, m_converter, objKey() );
}

//---------------------------------------------------------------------------
/// specialization for NamedRange_

template <typename T>
class DataObjectHandle<Gaudi::NamedRange_<T>> : public DataObjectHandleBase {
public:
  using ValueType = std::remove_cv_t<std::remove_pointer_t<typename T::value_type>>;
  using Range     = Gaudi::NamedRange_<typename ValueType::ConstVector>;

  using DataObjectHandleBase::DataObjectHandleBase;

  /**
   * Retrieve object from transient data store
   */
  Range get( const EventContext& ctx ) const;

  /**
   * Backward compatible version relying on the thread local EventContext.
   * This overload will be deprecated in a future release, migrate to the EventContext version.
   */
  // TO BE DEPRECATED: use get( const EventContext& ) instead
  Range get() const { return get( Gaudi::Hive::currentContext() ); }

  std::string pythonRepr() const override {
    return ::details::replace_all( DataObjectHandleBase::pythonRepr(), default_type,
                                   System::typeinfoName( typeid( Gaudi::NamedRange_<T> ) ) );
  }

private:
  mutable ::details::Converter_t<Range> m_converter = nullptr;
};

template <typename ValueType>
auto DataObjectHandle<Gaudi::NamedRange_<ValueType>>::get( const EventContext& ctx ) const -> Range {
  auto dataObj = fetch( ctx );
  if ( !dataObj ) {
    throw GaudiException( "Cannot retrieve \'" + objKey() + "\' from transient store.",
                          m_owner ? owner()->name() : "no owner", StatusCode::FAILURE );
  }
  return ::details::convert_range<ValueType>( dataObj, m_converter, objKey() );
}

//
//---------------------------------------------------------------------------
/// specialization for optional<NamedRange_>

template <typename T>
class DataObjectHandle<std::optional<Gaudi::NamedRange_<T>>> : public DataObjectHandleBase {
public:
  using ValueType = std::remove_cv_t<std::remove_pointer_t<typename T::value_type>>;
  using Range     = Gaudi::NamedRange_<typename ValueType::ConstVector>;

  using DataObjectHandleBase::DataObjectHandleBase;

  /**
   * Retrieve object from transient data store
   */
  std::optional<Range> get( const EventContext& ctx ) const;

  /**
   * Backward compatible version relying on the thread local EventContext.
   * This overload will be deprecated in a future release, migrate to the EventContext version.
   */
  // TO BE DEPRECATED: use get( const EventContext& ) instead
  std::optional<Range> get() const { return get( Gaudi::Hive::currentContext() ); }

  std::string pythonRepr() const override {
    return ::details::replace_all( DataObjectHandleBase::pythonRepr(), default_type,
                                   System::typeinfoName( typeid( std::optional<Gaudi::NamedRange_<T>> ) ) );
  }

private:
  mutable ::details::Converter_t<Range> m_converter = nullptr;
};

template <typename ValueType>
auto DataObjectHandle<std::optional<Gaudi::NamedRange_<ValueType>>>::get( const EventContext& ctx ) const
    -> std::optional<Range> {
  auto dataObj = fetch( ctx );
  if ( !dataObj ) return std::nullopt;
  return ::details::convert_range<ValueType>( dataObj, m_converter, objKey() );
}

//---------------------------------------------------------------------------
/// Read-only spans hide the payload's container and allocator types from readers.
template <typename T, std::size_t Extent>
class DataObjectHandle<std::span<const T, Extent>> : public DataObjectHandleBase {
public:
  using DataObjectHandleBase::DataObjectHandleBase;
  using View = std::span<const T, Extent>;

  View get( const EventContext& ctx ) const {
    auto view = getIfExists( ctx );
    if ( !view ) {
      throw GaudiException( "Cannot retrieve '" + objKey() + "' from transient store.",
                            m_owner ? owner()->name() : "no owner", StatusCode::FAILURE );
    }
    return *view;
  }

  std::optional<View> getIfExists( const EventContext& ctx ) const {
    auto object = fetch( ctx );
    if ( !object ) return std::nullopt;
    if ( auto storage = dynamic_cast<const ContiguousView<T>*>( object ) ) {
      auto view = storage->view();
      if ( Extent == std::dynamic_extent || view.size() == Extent ) return View{ view.data(), view.size() };
    }
    ::details::throwRangeConversionError( objKey(), typeid( View ), *object );
  }

  bool exist( const EventContext& ctx ) const { return getIfExists( ctx ).has_value(); }

  std::string pythonRepr() const override {
    return ::details::replace_all( DataObjectHandleBase::pythonRepr(), default_type,
                                   System::typeinfoName( typeid( View ) ) );
  }
};

//---------------------------------------------------------------------------
/// specialization for AnyDataWrapper
template <typename T>
class DataObjectHandle<AnyDataWrapper<T>> : public DataObjectHandleBase {
public:
  using DataObjectHandleBase::DataObjectHandleBase;

  /**
   * Retrieve object from transient data store
   */
  T* get( const EventContext& ctx ) const { return &_get( ctx, true )->getData(); }
  T* getIfExists( const EventContext& ctx ) const {
    auto data = _get( ctx, false );
    return data ? &data->getData() : nullptr;
  }

  /**
   * Register object in transient store
   */
  const T* put( const EventContext& ctx, T&& obj ) const {
    assert( m_init );
    auto objectp = std::make_unique<AnyDataWrapper<T>>( std::move( obj ) );
    if ( auto sc = m_EDS->registerObject( ctx, objKey(), objectp.get() ); sc.isFailure() ) {
      throw GaudiException( "Error in put of " + objKey(), "DataObjectHandle<AnyDataWrapper<T>>::put", sc );
    }
    return &objectp.release()->getData();
  }

  /**
   * Size of boxed item, if boxed item has a 'size' method
   */
  std::optional<std::size_t> size( const EventContext& ctx ) const {
    return _get( ctx, true )->size();
  } // Not sure about this, size shouldn't have an eventContext or shouldn't be public

  /**
   * Backward compatible versions relying on the thread local EventContext.
   * These overloads will be deprecated in a future release, migrate to the EventContext versions.
   */
  // TO BE DEPRECATED: use get( const EventContext& ) instead
  T* get() const { return get( Gaudi::Hive::currentContext() ); }
  // TO BE DEPRECATED: use getIfExists( const EventContext& ) instead
  T* getIfExists() const { return getIfExists( Gaudi::Hive::currentContext() ); }
  // TO BE DEPRECATED: use put( const EventContext&, T&& ) instead
  const T* put( T&& obj ) const { return put( Gaudi::Hive::currentContext(), std::move( obj ) ); }
  // TO BE DEPRECATED: use size( const EventContext& ) instead
  std::optional<std::size_t> size() const { return size( Gaudi::Hive::currentContext() ); }

  std::string pythonRepr() const override {
    return ::details::replace_all( DataObjectHandleBase::pythonRepr(), default_type,
                                   System::typeinfoName( typeid( T ) ) );
  }

private:
  AnyDataWrapper<T>* _get( const EventContext& ctx, bool mustExist ) const {
    auto obj = fetch( ctx );
    if ( !obj ) {
      if ( mustExist ) {
        throw GaudiException( "Cannot retrieve \'" + objKey() + "\' from transient store.",
                              m_owner ? owner()->name() : "no owner", StatusCode::FAILURE );

      } else {
        return nullptr;
      }
    }
#ifndef NDEBUG
    ::details::verifyType<AnyDataWrapper<T>>( obj );
#endif
    return static_cast<AnyDataWrapper<T>*>( obj );
  }
};

//---------------------------------------------------------------------------
/// specialization for AnyDataWithViewWrapper
template <typename View, typename Owned>
class DataObjectHandle<AnyDataWithViewWrapper<View, Owned>> : public DataObjectHandleBase {
public:
  using DataObjectHandleBase::DataObjectHandleBase;

  /**
   * Retrieve object from transient data store
   */
  View* get( const EventContext& ctx ) const { return &_get( ctx, true )->getData(); }
  View* getIfExists( const EventContext& ctx ) const {
    auto data = _get( ctx, false );
    return data ? &data->getData() : nullptr;
  }

  /**
   * Register object in transient store
   */
  const View* put( const EventContext& ctx, std::unique_ptr<AnyDataWithViewWrapper<View, Owned>> objectp ) const {
    assert( m_init );
    if ( auto sc = m_EDS->registerObject( ctx, objKey(), objectp.get() ); sc.isFailure() ) {
      throw GaudiException( "Error in put of " + objKey(), "DataObjectHandle<AnyDataWithViewWrapper<T>::put", sc );
    }
    return &objectp.release()->getData();
  }
  const View* put( const EventContext& ctx, Owned&& obj ) const {
    return put( ctx, std::make_unique<AnyDataWithViewWrapper<View, Owned>>( std::move( obj ) ) );
  }

  /**
   * Size of boxed item, if boxed item has a 'size' method
   */
  std::optional<std::size_t> size( const EventContext& ctx ) const {
    return _get( ctx, true )->size();
  } // Not sure here either

  /**
   * Backward compatible versions relying on the thread local EventContext.
   * These overloads will be deprecated in a future release, migrate to the EventContext versions.
   */
  // TO BE DEPRECATED: use get( const EventContext& ) instead
  View* get() const { return get( Gaudi::Hive::currentContext() ); }
  // TO BE DEPRECATED: use getIfExists( const EventContext& ) instead
  View* getIfExists() const { return getIfExists( Gaudi::Hive::currentContext() ); }
  // TO BE DEPRECATED: use put( const EventContext&, std::unique_ptr<AnyDataWithViewWrapper<View, Owned>> ) instead
  const View* put( std::unique_ptr<AnyDataWithViewWrapper<View, Owned>> objectp ) const {
    return put( Gaudi::Hive::currentContext(), std::move( objectp ) );
  }
  // TO BE DEPRECATED: use put( const EventContext&, Owned&& ) instead
  const View* put( Owned&& obj ) const { return put( Gaudi::Hive::currentContext(), std::move( obj ) ); }
  // TO BE DEPRECATED: use size( const EventContext& ) instead
  std::optional<std::size_t> size() const { return size( Gaudi::Hive::currentContext() ); }

  std::string pythonRepr() const override {
    return ::details::replace_all( DataObjectHandleBase::pythonRepr(), default_type,
                                   System::typeinfoName( typeid( View ) ) );
  }

private:
  AnyDataWithViewWrapper<View, Owned>* _get( const EventContext& ctx, bool mustExist ) const {
    auto obj = fetch( ctx );
    if ( !obj ) {
      if ( mustExist ) {
        throw GaudiException( "Cannot retrieve \'" + objKey() + "\' from transient store.",
                              m_owner ? owner()->name() : "no owner", StatusCode::FAILURE );

      } else {
        return nullptr;
      }
    }
#ifndef NDEBUG
    ::details::verifyType<AnyDataWithViewWrapper<View, Owned>>( obj );
#endif
    return static_cast<AnyDataWithViewWrapper<View, Owned>*>( obj );
  }
};

//---------------------------- user-facing interface ----------
namespace details {
  template <typename T, typename U = T>
  using WriteHandle = DataObjectHandle<Payload_t<Gaudi::DataHandle::Writer, T, U>>;
  template <typename T, typename U = T>
  using ReadHandle = DataObjectHandle<Payload_t<Gaudi::DataHandle::Reader, T, U>>;
} // namespace details

template <typename T>
class DataObjectReadHandle : public ::details::ReadHandle<T> {
  template <typename... Args, std::size_t... Is>
  DataObjectReadHandle( std::tuple<Args...>&& args, std::index_sequence<Is...> )
      : DataObjectReadHandle( std::get<Is>( std::move( args ) )... ) {}

public:
  static constexpr Gaudi::DataHandle::Mode mode_v = Gaudi::DataHandle::Reader;

  DataObjectReadHandle( const DataObjID& k, IDataHandleHolder* owner )
      : ::details::ReadHandle<T>{ k, Gaudi::DataHandle::Reader, owner } {}

  /// Autodeclaring constructor with property name, mode, key and documentation.
  /// @note the use of requires is required to avoid ambiguities
  template <std::derived_from<IProperty> OWNER, typename K>
  DataObjectReadHandle( OWNER* owner, std::string propertyName, K key = {}, std::string doc = "" )
      : ::details::ReadHandle<T>( std::move( key ), Gaudi::DataHandle::Reader, owner ) {
    auto p = owner->declareProperty( std::move( propertyName ), *this, std::move( doc ) );
    p->template setOwnerType<OWNER>();
  }

  template <typename... Args>
  DataObjectReadHandle( std::tuple<Args...>&& args )
      : DataObjectReadHandle( std::move( args ), std::index_sequence_for<Args...>{} ) {}
};

template <typename T, typename U = T>
class DataObjectWriteHandle : public ::details::WriteHandle<T, U> {
  template <typename... Args, std::size_t... Is>
  DataObjectWriteHandle( std::tuple<Args...>&& args, std::index_sequence<Is...> )
      : DataObjectWriteHandle( std::get<Is>( std::move( args ) )... ) {}

public:
  static constexpr Gaudi::DataHandle::Mode mode_v = Gaudi::DataHandle::Writer;

  DataObjectWriteHandle( const DataObjID& k, IDataHandleHolder* owner )
      : ::details::WriteHandle<T, U>{ k, Gaudi::DataHandle::Writer, owner } {}

  /// Autodeclaring constructor with property name, mode, key and documentation.
  /// @note the use of requires is required to avoid ambiguities
  template <std::derived_from<IProperty> OWNER, typename K>
  DataObjectWriteHandle( OWNER* owner, std::string propertyName, K key = {}, std::string doc = "" )
      : ::details::WriteHandle<T, U>( std::move( key ), Gaudi::DataHandle::Writer, owner ) {
    auto p = owner->declareProperty( std::move( propertyName ), *this, std::move( doc ) );
    p->template setOwnerType<OWNER>();
  }

  template <typename... Args>
  DataObjectWriteHandle( std::tuple<Args...>&& args )
      : DataObjectWriteHandle( std::move( args ), std::index_sequence_for<Args...>{} ) {}
};
