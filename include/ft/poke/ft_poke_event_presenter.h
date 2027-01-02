#pragma once

#include <ft/ft_entry.h>
#include <so/event/so_event_presenter.h>

// Sends the entry events (a Pokemon dies, a Pokemon starts, ...) to the observers of the entry. The trainer owns one for the
// Pokemon it tells about its own update.
class ftEntryEventPresenter : public soEventPresenter<ftEntryEventObserver> {
public:
    // BYTES: the entry events are the third unit (2) of the entry's event manager.
    ftEntryEventPresenter(s16 manageId) : soEventPresenter<ftEntryEventObserver>(manageId, 2, soEventPresenterLocalStoreTag()) { }
    virtual ~ftEntryEventPresenter() { }
    bool notifyEventPokemonRequestChange(Vec3f* pos, float* lr) {
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (int i = 0; i < (s32)list->size(); i++) {
            if (list->atIndex(i)->notifyEventPokemonRequestChange(pos, lr) == 1) {
                return true;
            }
        }
        return false;
    }
    void notifyEventPokemonTrainerUpdate() {
        // MATCH-ONLY: the index is declared before the list, which gives the original registers.
        int i;
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonTrainerUpdate();
        }
    }
    void notifyEventSetRumble(int kind, int unk) {
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventSetRumble(kind, unk);
        }
    }
    void notifyEventStopRumble(int kind) {
#ifdef FT_POKETRAINER_PRESENTER_CHECK_MANAGE_ID
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList(true);
#else
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
#endif
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventStopRumble(kind);
        }
    }
};

// Tells the observers of the entry about the Pokemon's events.
class ftPokeEventPresenter : public ftEntryEventPresenter {
public:
    ftPokeEventPresenter(s16 manageId) : ftEntryEventPresenter(manageId) { }
    virtual ~ftPokeEventPresenter() { }
    // HYPOTHESIS: inline presenter helpers in the style of the trainer's ftEntryEventPresenter: each tells every observer.
    void notifyEventPokemonStart(int taskId) {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonStart(taskId);
        }
    }
    void notifyEventPokemonCollect() {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonCollect();
        }
    }
    void notifyEventPokemonChangeCancel() {
        soInstanceManagerFullProperty<ftEntryEventObserver*>* list = getObserverList();
        for (int i = 0; i < (s32)list->size(); i++) {
            list->atIndex(i)->notifyEventPokemonChangeCancel();
        }
    }
};
