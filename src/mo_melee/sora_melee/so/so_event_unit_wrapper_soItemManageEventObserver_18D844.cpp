#include <so/event/so_event_system.h>

class soItemManageEventObserver;

// The first live wrapper methods and the associated vtable are emitted in this unit.
template <>
class soEventUnitWrapper<soItemManageEventObserver> : public soEventUnit {
public:
    virtual s16 getEventId();
    virtual ~soEventUnitWrapper();

    virtual s16 addObserverSub(soItemManageEventObserver*, s8) = 0;
    virtual soInstanceManagerFullProperty<soItemManageEventObserver*>* getObserverListSub() = 0;

    bool isValid() const { return m_managerID != -1; }

    s16 m_managerID;
    s16 m_eventID;
};

__declspec(weak) soEventUnitWrapper<soItemManageEventObserver>::~soEventUnitWrapper() {
    if (isValid())
        soEventSystem::getInstance()->getManager(m_managerID)->eraseUnit(m_eventID);
}

__declspec(weak) s16 soEventUnitWrapper<soItemManageEventObserver>::getEventId() {
    return m_eventID;
}
