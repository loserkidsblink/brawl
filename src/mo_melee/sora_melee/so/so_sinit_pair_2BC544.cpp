// The 11-slot energy manager, its array list and the manager's adjustor thunks.
// The module constructor in it_kinetic_module_impl.cpp uses the same specialization.
#define SO_INSTANCE_UNIT_LOCAL_TEMPLATE
#define SO_INSTANCE_UNIT_EXTERNAL_FULL_PROPERTY_CTOR
#define SO_INSTANCE_UNIT_EXTERNAL_GET_ATTRIBUTE
#define SO_INSTANCE_UNIT_PTR_DTOR
#define SO_ARRAY_LIST_OUT_OF_CLASS
#define SO_ARRAY_LIST_UNIQ_HELPERS
#define IT_KINETIC_MODULE_IMPL_FULL

#include <it/item.h>
#include <it/kinetic/it_kinetic_module_impl.h>
#include <types.h>

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::add(soKineticEnergy*& elm, s32 id, soAttributeFlag attr, s16 prio) {
    s32 prevPos = size() - 1;
    if (prio >= 0) {
        prevPos = findInsertPos(prio);
    }
    s32 idx = m_arrayList.insertSubPublic(prevPos, id);
    if (idx >= 0) {
        m_arrayList.atArrayIndex(idx) = soInstanceUnitFullProperty<soKineticEnergy*>(elm, id, attr, prio);
    }
    return idx;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::erase(s32 id) {
    m_arrayList.eraseSubPublic(id);
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::clear() {
    m_arrayList.clear();
}

soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::at(s32 id) {
    isContain(id);
    return m_arrayList.atArrayIndex(id).m_element;
}

soKineticEnergy*& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::atIndex(s32 idx) {
    return m_arrayList.at(idx).m_element;
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::set(soKineticEnergy* const& elm, s32 id) {
    soKineticEnergy*& dst = at(id);
    dst = elm;
}

u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::size() const {
    return m_arrayList.size();
}

bool soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::isContain(s32 id) const {
    return m_arrayList.isInUse(id);
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getAttributeArray(soAttributeFlag mask, soArray<soKineticEnergy**>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        soArrayListUnit<soInstanceUnitFullProperty<soKineticEnergy*>, s8>* unit = &m_arrayList.getUnits()[idx];
        soAttributeFlag attr = unit->m_element.getAttribute();
        if (attr.m_mask & mask.m_mask) {
            if (idx >= 0)
                static_cast<void>(m_arrayList.capacity());
            arr.push(&unit->m_element.m_element);
        }
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = unit->m_next;
    }
}

soAttributeFlag soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getAttribute(s32 id) const {
    if (!isContain(id)) {
        return soAttributeFlag(0);
    }
    return m_arrayList.atArrayIndex(id).getAttribute();
}

void soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getPriorityArray(soArray<soKineticEnergy**>& arr) {
    s32 idx = m_arrayList.getTopIndex();
    while (idx >= 0) {
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        arr.push(&m_arrayList.getUnits()[idx].m_element.m_element);
        if (idx >= 0)
            static_cast<void>(m_arrayList.capacity());
        idx = m_arrayList.getUnits()[idx].m_next;
    }
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getId(s32 idx) {
    return m_arrayList.at(idx).m_id;
}

u32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::capacity() {
    return m_arrayList.capacity();
}

soInstanceUnitFullProperty<soKineticEnergy*>& soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::atUnitIndexFast(s32 idx) {
    return m_arrayList.at(idx);
}

s32 soInstanceManagerFullPropertyUniqImpl<soKineticEnergy*, 11>::getIndex(s32 id) const {
    return id;
}

template soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::~soArrayList();

template s32 soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::size() const;
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::clear();
template s32 soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::capacity() const;
template s32 soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::insertSub(s32,s32);
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::eraseSub(s32);
template soInstanceUnitFullProperty<soKineticEnergy*>& soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::at(s32);
template soInstanceUnitFullProperty<soKineticEnergy*> const& soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::at(s32) const;
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::unshift(soInstanceUnitFullProperty<soKineticEnergy*> const&);
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::shift();
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::push(soInstanceUnitFullProperty<soKineticEnergy*> const&);
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::pop();
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::insert(s32,soInstanceUnitFullProperty<soKineticEnergy*> const&);
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::erase(s32);
template bool soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::isFull() const;
template void soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::set(s32,soInstanceUnitFullProperty<soKineticEnergy*> const&,s32);
template bool soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::isNull() const;
template s32 soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::shiftFreeArrayIndex(s32);
template s32 soArrayList<soInstanceUnitFullProperty<soKineticEnergy*>, 11>::getArrayIndex(s32) const;


// TODO: clean up - placeholder pair type and names; replace with the real static object type (and real
// symbol names) once the owner of these two bss statics is identified.
struct SinitPair {
    s32 m_a;
    s32 m_b;
    SinitPair(s32 a, s32 b) : m_a(a), m_b(b) {}
};

SinitPair lbl_27_bss_7168(0xFF, 0);
SinitPair lbl_27_bss_7170(0xFF, 1);
