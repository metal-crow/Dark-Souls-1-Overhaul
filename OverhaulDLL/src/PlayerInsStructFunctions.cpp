#include "PlayerInsStructFunctions.h"
#include "FrpgHavokManImpStructFunctions.h"
#include "DamageManStructFunctions.h"
#include "Rollback.h"
#include "AttachSysSlotStructsFunctions.h"
#include "PadManipulatorStructFunctions.h"
#include "StateSerializer.h"
#include "PlayerHandles.h"
#include "GameData.h"
#include <unordered_map>

typedef void* falloc(uint64_t, uint64_t, uint32_t);


void copy_PlayerIns(PlayerIns* to, const PlayerIns* from, StateTarget target)
{
    Game::SuspendThreads();

    copy_ChrIns(&to->chrins, &from->chrins, target);
    copy_PlayerGameData(to->playergamedata, from->playergamedata, target);
    memcpy(to->data_0, from->data_0, sizeof(to->data_0));
    memcpy(&to->unk_7a8, &from->unk_7a8, 16);
    memcpy(&to->unk_7d0, &from->unk_7d0, 8);
    copy_RingEquipCtrl(to->ringequipctrl, from->ringequipctrl, target);
    copy_WeaponEquipCtrl(to->weaponequipctrl, from->weaponequipctrl, target);
    copy_ProEquipCtrl(to->proequipctrl, from->proequipctrl, target);
    to->curSelectedMagicId = from->curSelectedMagicId;
    to->curUsedItem = from->curUsedItem;
    to->override_itemId = from->override_itemId;
    to->override_equipped_magicId = from->override_equipped_magicId;
    to->using_override = from->using_override;
    to->unk_834 = from->unk_834;
    copy_ChrAsm(to->chrasm, from->chrasm);
    //copy_ChrAsmModelRes(to->chrAsmModelRes, from->chrAsmModelRes, target); //This is dynamically re-drawn every frame by the game
    copy_ChrAsmModel(to->chrAsmModel, from->chrAsmModel, target);
    memcpy(&to->headSize, &from->headSize, 24);
    memcpy(&to->unk_880, &from->unk_880, 0x50);
    memcpy(to->data_5, from->data_5, sizeof(to->data_5));
    memcpy(to->data_5a, from->data_5a, sizeof(to->data_5a));
    memcpy(to->data_6, from->data_6, sizeof(to->data_6));

    Game::ResumeThreads();
}

PlayerIns* init_PlayerIns()
{
    PlayerIns* local_PlayerIns = (PlayerIns*)malloc_(sizeof(PlayerIns));

    ChrIns* pChrIns = init_ChrIns();
    local_PlayerIns->chrins = *pChrIns;
    free(pChrIns);
    local_PlayerIns->playergamedata = init_PlayerGameData();
    local_PlayerIns->ringequipctrl = init_RingEquipCtrl();
    local_PlayerIns->weaponequipctrl = init_WeaponEquipCtrl();
    local_PlayerIns->proequipctrl = init_ProEquipCtrl();
    local_PlayerIns->chrasm = init_ChrAsm();
    local_PlayerIns->chrAsmModelRes = init_ChrAsmModelRes();
    local_PlayerIns->chrAsmModel = init_ChrAsmModel();

    return local_PlayerIns;
}

void free_PlayerIns(PlayerIns* to)
{
    free_ChrIns(&to->chrins, false);
    free_PlayerGameData(to->playergamedata);
    free_RingEquipCtrl(to->ringequipctrl);
    free_WeaponEquipCtrl(to->weaponequipctrl);
    free_ProEquipCtrl(to->proequipctrl);
    free_ChrAsm(to->chrasm);
    free_ChrAsmModelRes(to->chrAsmModelRes);
    free_ChrAsmModel(to->chrAsmModel);

    free(to);
}


void copy_ChrAsm(ChrAsm* to, const ChrAsm* from)
{
    to->equipped_weapon_style = from->equipped_weapon_style;
    to->l_hand_equipped_index = from->l_hand_equipped_index;
    to->r_hand_equipped_index = from->r_hand_equipped_index;
    to->l_arrow_equipped_index = from->l_arrow_equipped_index;
    to->r_arrow_equipped_index = from->r_arrow_equipped_index;
    to->l_bolt_equipped_index = from->l_bolt_equipped_index;
    to->r_bolt_equipped_index = from->r_bolt_equipped_index;
    memcpy(to->equip_items, from->equip_items, sizeof(to->equip_items));
    to->transformProtectorId = from->transformProtectorId;
    to->transformProtectorId_HalfCamo = from->transformProtectorId_HalfCamo;
    to->unk_7c = from->unk_7c;
}

ChrAsm* init_ChrAsm()
{
    ChrAsm* local_ChrAsm = (ChrAsm*)malloc_(sizeof(ChrAsm));
    return local_ChrAsm;
}

void free_ChrAsm(ChrAsm* to)
{
    free(to);
}


void copy_ChrAsmModelRes(ChrAsmModelRes* to, const ChrAsmModelRes* from, StateTarget target)
{
    memcpy(&to->magic_state, &from->magic_state, 0x28);
    for (size_t i = 0; i < 14; i++)
    {
        copy_ChrAsmModelRes_Elem(&to->arry[i], &from->arry[i], target);
    }
}

ChrAsmModelRes* init_ChrAsmModelRes()
{
    ChrAsmModelRes* local_ChrAsmModelRes = (ChrAsmModelRes*)malloc_(sizeof(ChrAsmModelRes));

    for (size_t i = 0; i < 14; i++)
    {
        ChrAsmModelRes_Elem* local_elem = init_ChrAsmModelRes_Elem();
        local_ChrAsmModelRes->arry[i] = *local_elem;
        free(local_elem);
    }

    return local_ChrAsmModelRes;
}

void free_ChrAsmModelRes(ChrAsmModelRes* to)
{
    for (size_t i = 0; i < 14; i++)
    {
        free_ChrAsmModelRes_Elem(&to->arry[i], false);
    }
    free(to);
}


void copy_ChrAsmModelRes_Elem(ChrAsmModelRes_Elem* to, const ChrAsmModelRes_Elem* from, StateTarget target)
{
    to->curModelId = from->curModelId;
    to->newModelId = from->newModelId;
    to->PartsbndFileCap2 = NULL; //this should always be null since it's just tmp storage for 1 frame
    memcpy(&to->unk_18, &from->unk_18, 0x38);
}

ChrAsmModelRes_Elem* init_ChrAsmModelRes_Elem()
{
    ChrAsmModelRes_Elem* local_ChrAsmModelRes_Elem = (ChrAsmModelRes_Elem*)malloc_(sizeof(ChrAsmModelRes_Elem));
    return local_ChrAsmModelRes_Elem;
}

void free_ChrAsmModelRes_Elem(ChrAsmModelRes_Elem* to, bool freeself)
{
    if (freeself)
    {
        free(to);
    }
}


void copy_ChrAsmModel(ChrAsmModel* to, const ChrAsmModel* from, StateTarget target)
{
    memcpy(&to->unk_8, &from->unk_8, 0x10);
    memcpy(to->fieldE0, from->fieldE0, sizeof(to->fieldE0));
    memcpy(&to->unk_68, &from->unk_68, 0x18);
    to->data_3a = from->data_3a;
    memcpy(&to->unk_a0, &from->unk_a0, 0x28);
    memcpy(&to->hairColor, &from->hairColor, 0x80);
    memcpy(to->filecap_array, from->filecap_array, sizeof(to->filecap_array));
    to->unk_1c8 = from->unk_1c8;
    memcpy(to->unk_1c9, from->unk_1c9, sizeof(to->unk_1c9));
}

ChrAsmModel* init_ChrAsmModel()
{
    ChrAsmModel* local_ChrAsmModel = (ChrAsmModel*)malloc_(sizeof(ChrAsmModel));
    return local_ChrAsmModel;
}

void free_ChrAsmModel(ChrAsmModel* to)
{
    free(to);
}


void copy_ProEquipCtrl(ProEquipCtrl* to, const ProEquipCtrl* from, StateTarget target)
{
    copy_SpecialEffect(to->spEffectList, from->spEffectList, target);
    //there should always be 5 armors (4 equip and a hair)
    if (from->array_len != 5)
    {
        FATALERROR("Got %d for ProEquipCtrl->array_len, should be 5", from->array_len);
    }
    to->array_len = 5;
    to->equipped_armors_ids[0] = from->equipped_armors_ids[0];
    to->equipped_armors_ids[1] = from->equipped_armors_ids[1];
    to->equipped_armors_ids[2] = from->equipped_armors_ids[2];
    to->equipped_armors_ids[3] = from->equipped_armors_ids[3];
    to->equipped_armors_ids[4] = from->equipped_armors_ids[4];
}

ProEquipCtrl* init_ProEquipCtrl()
{
    ProEquipCtrl* local_ProEquipCtrl = (ProEquipCtrl*)malloc_(sizeof(ProEquipCtrl));
    uint32_t* local_ProEquipCtrl_equipped_armors_ids = (uint32_t*)malloc_(sizeof(uint32_t) * 5);

    local_ProEquipCtrl->spEffectList = init_SpecialEffect();
    local_ProEquipCtrl->equipped_armors_ids = local_ProEquipCtrl_equipped_armors_ids;

    return local_ProEquipCtrl;
}

void free_ProEquipCtrl(ProEquipCtrl* to)
{
    free_SpecialEffect(to->spEffectList);
    free(to->equipped_armors_ids);

    free(to);
}


void copy_WeaponEquipCtrl(WeaponEquipCtrl* to, const WeaponEquipCtrl* from, StateTarget target)
{
    copy_SpecialEffect(to->spEffectList, from->spEffectList, target);
    //there should always be 2 weapons
    if (from->array_len != 2)
    {
        FATALERROR("Got %d for WeaponEquipCtrl->array_len", from->array_len);
    }
    to->array_len = 2;
    to->equipped_weapons_ids[0] = from->equipped_weapons_ids[0];
    to->equipped_weapons_ids[1] = from->equipped_weapons_ids[1];
}

WeaponEquipCtrl* init_WeaponEquipCtrl()
{
    WeaponEquipCtrl* local_WeaponEquipCtrl = (WeaponEquipCtrl*)malloc_(sizeof(WeaponEquipCtrl));
    uint32_t* local_WeaponEquipCtrl_equipped_weapons_ids = (uint32_t*)malloc_(sizeof(uint32_t) * 2);

    local_WeaponEquipCtrl->spEffectList = init_SpecialEffect();
    local_WeaponEquipCtrl->equipped_weapons_ids = local_WeaponEquipCtrl_equipped_weapons_ids;

    return local_WeaponEquipCtrl;
}

void free_WeaponEquipCtrl(WeaponEquipCtrl* to)
{
    free_SpecialEffect(to->spEffectList);
    free(to->equipped_weapons_ids);

    free(to);
}


void copy_RingEquipCtrl(RingEquipCtrl* to, const RingEquipCtrl* from, StateTarget target)
{
    copy_SpecialEffect(to->spEffectList, from->spEffectList, target);
    //there should always be 2 rings
    if (from->array_len != 2)
    {
        FATALERROR("Got %d for RingEquipCtrl->array_len", from->array_len);
    }
    to->array_len = 2;
    to->equipped_rings_ids[0] = from->equipped_rings_ids[0];
    to->equipped_rings_ids[1] = from->equipped_rings_ids[1];
}

RingEquipCtrl* init_RingEquipCtrl()
{
    RingEquipCtrl* local_RingEquipCtrl = (RingEquipCtrl*)malloc_(sizeof(RingEquipCtrl));
    uint32_t* local_RingEquipCtrl_equipped_rings_ids = (uint32_t*)malloc_(sizeof(uint32_t) * 2);

    local_RingEquipCtrl->spEffectList = init_SpecialEffect();
    local_RingEquipCtrl->equipped_rings_ids = local_RingEquipCtrl_equipped_rings_ids;

    return local_RingEquipCtrl;
}

void free_RingEquipCtrl(RingEquipCtrl* to)
{
    free_SpecialEffect(to->spEffectList);
    free(to->equipped_rings_ids);

    free(to);
}


void copy_PlayerGameData(PlayerGameData* to, const PlayerGameData* from, StateTarget target)
{
    //player_number_1indexed is session bookkeeping a live-only step sets (once, at the first item use), so a load keeps the live value
    const int32_t live_player_number = to->attribs.player_number_1indexed;
    //save_replenishable_item_count isn't important to rollback, it's just used to save estus amounts to the save file.
    // so we keep it to the live value and undo the below copy operation
    const uint8_t live_save_replenishable_item_count = to->attribs.save_replenishable_item_count;
    copy_PlayerGameData_AttributeInfo(&to->attribs, &from->attribs);
    if (target == StateTarget::ToGame)
    {
        to->attribs.player_number_1indexed = live_player_number;
        to->attribs.save_replenishable_item_count = live_save_replenishable_item_count;
    }
    copy_EquipGameData(&to->equipGameData, &from->equipGameData, target);
    copy_PlayerGameData_ChrProperties(&to->ChrProperties, &from->ChrProperties);
}

PlayerGameData* init_PlayerGameData()
{
    PlayerGameData* local_PlayerGameData = (PlayerGameData*)malloc_(sizeof(PlayerGameData));

    EquipGameData* pEquipGameData = init_EquipGameData();
    local_PlayerGameData->equipGameData = *pEquipGameData;
    free(pEquipGameData);

    return local_PlayerGameData;
}

void free_PlayerGameData(PlayerGameData* to)
{
    free_EquipGameData(&to->equipGameData, false);

    free(to);
}


void copy_PlayerGameData_ChrProperties(PlayerGameData_ChrProperties* to, const PlayerGameData_ChrProperties* from)
{
    memcpy(to, from, sizeof(PlayerGameData_ChrProperties));
}


//The inventory's item list. Using an item rewrites its entry (Estus's item id counts its charges down), so it has to roll back.
//A local copy owns its list in equippedInventory.itemlist2, sized by itemList2_len; game-side only the entries and counts are written.
static void copy_EquipInventoryData(EquipInventoryData* to, const EquipInventoryData* from, StateTarget target)
{
    if (from->itemlist2 == NULL || from->itemList2_len == 0)
    {
        return;
    }
    if (target == StateTarget::ToGame)
    {
        //the game sizes this list once, so a different length means it is not the list we saved
        if (to->itemlist2 == NULL || to->itemList2_len != from->itemList2_len)
        {
            return;
        }
    }
    else if (to->itemlist2 == NULL || to->itemList2_len != from->itemList2_len)
    {
        free(to->itemlist2);
        to->itemlist2 = (EquipInventoryDataItem*)malloc_(sizeof(EquipInventoryDataItem) * from->itemList2_len);
        to->itemList2_len = from->itemList2_len;
    }
    memcpy(to->itemlist2, from->itemlist2, sizeof(EquipInventoryDataItem) * from->itemList2_len);
    to->itemCount = from->itemCount;
    to->keyCount = from->keyCount;
    to->highestItemIndex = from->highestItemIndex;
    to->index_of_last_pickedup_item = from->index_of_last_pickedup_item;
}

void copy_EquipGameData(EquipGameData* to, const EquipGameData* from, StateTarget target)
{
    memcpy(to->EquipItemToInventoryIndexMap, from->EquipItemToInventoryIndexMap, sizeof(to->EquipItemToInventoryIndexMap)); //Part of input
    memcpy(to->EquipItemToInventoryIndexMap_index_updated, from->EquipItemToInventoryIndexMap_index_updated, sizeof(to->EquipItemToInventoryIndexMap_index_updated)); //Part of input
    copy_ChrAsm(&to->chrasm, &from->chrasm);
    copy_EquipInventoryData(&to->equippedInventory, &from->equippedInventory, target);
    copy_EquipMagicData(to->equipMagicData, from->equipMagicData);
    copy_EquipItemData(&to->equippedItemsInQuickbar, &from->equippedItemsInQuickbar);
    to->amountOfItemUsedFromInventory = from->amountOfItemUsedFromInventory;
    to->itemInventoryIdCurrentlyBeingUsedFromInventory = from->itemInventoryIdCurrentlyBeingUsedFromInventory;
}

EquipGameData* init_EquipGameData()
{
    EquipGameData* local_EquipGameData = (EquipGameData*)malloc_(sizeof(EquipGameData));

    local_EquipGameData->equipMagicData = init_EquipMagicData();

    return local_EquipGameData;
}

void free_EquipGameData(EquipGameData* to, bool freeself)
{
    free_EquipMagicData(to->equipMagicData);
    free(to->equippedInventory.itemlist2);
    to->equippedInventory.itemlist2 = NULL;

    if (freeself)
    {
        free(to);
    }
}


void copy_EquipItemData(EquipItemData* to, const EquipItemData* from)
{
    memcpy(to->quickbar, from->quickbar, sizeof(to->quickbar));
    to->selectedQuickbarItem = from->selectedQuickbarItem;
}


void copy_EquipMagicData(EquipMagicData* to, const EquipMagicData* from)
{
    memcpy(to->equippedMagicList, from->equippedMagicList, sizeof(to->equippedMagicList));
    to->curSelectedMagicSlot = from->curSelectedMagicSlot;
}

EquipMagicData* init_EquipMagicData()
{
    EquipMagicData* local_EquipMagicData = (EquipMagicData*)malloc_(sizeof(EquipMagicData));
    return local_EquipMagicData;
}

void free_EquipMagicData(EquipMagicData* to)
{
    free(to);
}


void copy_PlayerGameData_AttributeInfo(PlayerGameData_AttributeInfo* to, const PlayerGameData_AttributeInfo* from)
{
    memcpy(to, from, sizeof(PlayerGameData_AttributeInfo));
}


/*
 * The character's model: its world matrix and bones (see struct ChrModel).
 * The model and it's bones are used to determine where hitboxes and bullets spawn, so it's important for rollback
 * A local copy is a ChrModel holding only the important bits
 */
void copy_ChrModel(ChrModel* to, const ChrModel* from, StateTarget target)
{
    if (to == NULL || from == NULL)
    {
        FATALERROR("copy_ChrModel: the character's model %p or its copy %p is missing", from, to);
    }
    const MdlMtx* from_bones = from->bones();
    MdlMtx* to_bones = to->bones();
    if (from_bones->bone_count > 1024 || (from_bones->bone_count > 0 && from_bones->bone_matrices == NULL))
    {
        FATALERROR("copy_ChrModel: model %p has an unexpected bone set (%u bones at %p)", from, from_bones->bone_count, from_bones->bone_matrices);
    }
    if (target == StateTarget::ToGame)
    {
        if (to_bones->bone_count != from_bones->bone_count)
        {
            FATALERROR("copy_ChrModel: the model has %u bones, the saved state %u", to_bones->bone_count, from_bones->bone_count);
        }
    }
    else if (to_bones->bone_count != from_bones->bone_count)
    {
        free(to_bones->bone_matrices);
        to_bones->bone_matrices = from_bones->bone_count > 0 ? (float*)malloc_((size_t)from_bones->bone_count * 0x30) : NULL;
        to_bones->bone_count = from_bones->bone_count;
    }
    memcpy(to->world_matrix, from->world_matrix, sizeof(to->world_matrix));
    if (from_bones->bone_count > 0)
    {
        memcpy(to_bones->bone_matrices, from_bones->bone_matrices, (size_t)from_bones->bone_count * 0x30);
    }
}

ChrModel* init_ChrModel()
{
    ChrModel* local = (ChrModel*)malloc_(sizeof(ChrModel));
    memset(local, 0, sizeof(ChrModel));
    return local;
}

void free_ChrModel(ChrModel* to)
{
    if (to != NULL)
    {
        free(to->mtx.bone_matrices);
        free(to);
    }
}

void copy_ChrIns(ChrIns* to, const ChrIns* from, StateTarget target)
{
    //copy_ChrIns_field0x18(to->field0x18, from->field0x18);
    copy_ChrModel(to->chrModel, from->chrModel, target);
    copy_PlayerCtrl(to->playerCtrl, from->playerCtrl, target);
    copy_PadManipulator(to->padManipulator, from->padManipulator);
    to->CharaInitParamID = from->CharaInitParamID;
    memcpy(&to->unk_16c, &from->unk_16c, 0x10);
    to->lowerThrowAnim = from->lowerThrowAnim;
    to->upperThrowAnim = from->upperThrowAnim;
    *to->equippedWeaponData = *from->equippedWeaponData;
    to->lockedOn = from->lockedOn;
    memcpy(to->lockon_position, from->lockon_position, sizeof(to->lockon_position));
    to->curToughness = from->curToughness;
    to->maxToughness = from->maxToughness;
    to->toughnessUnk1 = from->toughnessUnk1;
    to->toughnessRefillTimer = from->toughnessRefillTimer;
    to->toughnessUnk2 = from->toughnessUnk2;
    to->curSelectedMagicId = from->curSelectedMagicId;
    to->curUsedItem = from->curUsedItem;
    to->current_attack_type = from->current_attack_type;
    to->unk_1e0 = from->unk_1e0;
    copy_SpecialEffect(to->specialEffects, from->specialEffects, target);
    copy_QwcSpEffectEquipCtrl(to->qwcSpEffectEquipCtrl, from->qwcSpEffectEquipCtrl);
    memcpy(&to->unk_288, &from->unk_288, 0x10);
    if (to->pendingAttackInfo == NULL && from->pendingAttackInfo != NULL)
    {
        switch (target) {
        case StateTarget::ToGame:
            to->pendingAttackInfo = (AttackInfo*)Game::game_malloc(sizeof(AttackInfo), 0x10, *(uint64_t*)Game::internal_heap_3);
            break;
        case StateTarget::ToLocal:
        case StateTarget::Copy:
            to->pendingAttackInfo = init_AttackInfo();
            break;
        }
    }
    if (to->pendingAttackInfo != NULL && from->pendingAttackInfo == NULL)
    {
        switch (target)
        {
        case StateTarget::ToGame:
            Game::game_free(to->pendingAttackInfo);
            break;
        case StateTarget::ToLocal:
        case StateTarget::Copy:
            free_AttackInfo(to->pendingAttackInfo);
            break;
        }
        to->pendingAttackInfo = NULL;
    }
    if (to->pendingAttackInfo != NULL && from->pendingAttackInfo != NULL)
    {
        copy_AttackInfo(to->pendingAttackInfo, from->pendingAttackInfo, target);
    }
    memcpy(&to->unk_2a0, &from->unk_2a0, 0x30);
    copy_ChrIns_field0x2c8(to->field0x2c8, from->field0x2c8);
    memcpy(&to->unk_2d8, &from->unk_2d8, 0x98);
    copy_map_part_link(&to->hitins_1, from->hitins_1, target);
    copy_map_part_link(&to->hitins_2, from->hitins_2, target);
    memcpy(&to->unk_380, &from->unk_380, 8);
    copy_ChrAttachSys(&to->chrattachsys, &from->chrattachsys, target);
    to->curHp = from->curHp;
    to->maxHp = from->maxHp;
    to->curMp = from->curMp;
    to->maxMp = from->maxMp;
    to->curSp = from->curSp;
    to->maxSp = from->maxSp;
    to->damage_taken_scalar = from->damage_taken_scalar;
    memcpy(to->unk_404, from->unk_404, sizeof(to->unk_404));
    to->PoisonResist = from->PoisonResist;
    to->ToxicResist = from->ToxicResist;
    to->BleedResist = from->BleedResist;
    to->CurseResist = from->CurseResist;
    to->resistPoisonTotal = from->resistPoisonTotal;
    to->resistPlagueTotal = from->resistPlagueTotal;
    to->resistBleedingTotal = from->resistBleedingTotal;
    to->resistCurseTotal = from->resistCurseTotal;
    memcpy(to->unk_438, from->unk_438, sizeof(to->unk_438));
    copy_EntityThrowAnimationStatus(to->throw_animation_info, from->throw_animation_info, target);
    memcpy(&to->unk_450, &from->unk_450, 0x18);
    memcpy(&to->unk_470, &from->unk_470, 0x50);
    memcpy(&to->unk_4d8, &from->unk_4d8, 0x18);
    memcpy(&to->unk_518, &from->unk_518, 0x58);
}

ChrIns* init_ChrIns()
{
    ChrIns* local_ChrIns = (ChrIns*)malloc_(sizeof(ChrIns));

    //local_ChrIns->field0x18 = init_ChrIns_field0x18();
    local_ChrIns->chrModel = init_ChrModel();
    local_ChrIns->playerCtrl = init_PlayerCtrl();
    local_ChrIns->padManipulator = init_PadManipulator();
    local_ChrIns->equippedWeaponData = (EquippedWeaponData*)malloc_(sizeof(EquippedWeaponData));
    local_ChrIns->specialEffects = init_SpecialEffect();
    local_ChrIns->qwcSpEffectEquipCtrl = init_QwcSpEffectEquipCtrl();
    local_ChrIns->field0x2c8 = init_ChrIns_field0x2c8();
    local_ChrIns->hitins_1 = NULL;
    local_ChrIns->hitins_2 = NULL;
    auto local_chrattach_sys = init_ChrAttachSys();
    local_ChrIns->chrattachsys = *local_chrattach_sys;
    free(local_chrattach_sys);
    local_ChrIns->throw_animation_info = init_EntityThrowAnimationStatus();

    return local_ChrIns;
}

void free_ChrIns(ChrIns* to, bool freeself)
{
    //free_ChrIns_field0x18(to->field0x18);
    free_ChrModel(to->chrModel);
    to->chrModel = NULL;
    free_PlayerCtrl(to->playerCtrl);
    free_PadManipulator(to->padManipulator);
    free(to->equippedWeaponData);
    free_SpecialEffect(to->specialEffects);
    free_QwcSpEffectEquipCtrl(to->qwcSpEffectEquipCtrl);
    free_ChrIns_field0x2c8(to->field0x2c8);
    free_ChrAttachSys(&to->chrattachsys, false);
    free_EntityThrowAnimationStatus(to->throw_animation_info);
    free_AttackInfo(to->pendingAttackInfo);

    if (freeself)
    {
        free(to);
    }
}


void copy_ChrAttachSys(ChrAttachSys* to, const ChrAttachSys* from, StateTarget target)
{
    if (to->SysSlots != NULL && from->SysSlots != NULL)
    {
        //free_AttachSysSlot recursively frees the whole chain AND any embedded dynamic arrays
        free_AttachSysSlot(to->SysSlots, target);
        to->SysSlots = NULL;
    }
    if (to->SysSlots == NULL && from->SysSlots != NULL)
    {
        to->SysSlots = init_AttachSysSlot((AttachSysSlotType)from->SysSlots->slotType, target);
    }
    if (to->SysSlots != NULL)
    {
        copy_AttachSysSlot(&(to->SysSlots), from->SysSlots, target);
    }
}

ChrAttachSys* init_ChrAttachSys()
{
    ChrAttachSys* local = (ChrAttachSys*)malloc_(sizeof(ChrAttachSys));

    local->SysSlots = NULL;

    return local;
}

void free_ChrAttachSys(ChrAttachSys* to, bool freeself)
{
    //ChrAttachSys is always managed as part of our local rollback snapshots, so targets are always MSVC-heap
    free_AttachSysSlot(to->SysSlots, StateTarget::ToLocal);
    to->SysSlots = NULL;

    if (freeself)
    {
        free(to);
    }
}

void copy_ChrIns_field0x18(ChrIns_field0x18* to, const ChrIns_field0x18* from)
{
    memcpy(to, from, sizeof(ChrIns_field0x18));
}

ChrIns_field0x18* init_ChrIns_field0x18()
{
    ChrIns_field0x18* local_ChrIns_field0x18 = (ChrIns_field0x18*)malloc_(sizeof(ChrIns_field0x18));
    return local_ChrIns_field0x18;
}

void free_ChrIns_field0x18(ChrIns_field0x18* to)
{
    free(to);
}


void copy_ChrIns_field0x2c8(ChrIns_field0x2c8* to, const ChrIns_field0x2c8* from)
{
    memcpy(&to->unk_8, &from->unk_8, 0x18);
    to->unk_28 = from->unk_28;
    to->unk_2c = from->unk_2c;
    memcpy(&to->unk_38, &from->unk_38, 0x10);
    to->unk_50 = from->unk_50;
}

ChrIns_field0x2c8* init_ChrIns_field0x2c8()
{
    ChrIns_field0x2c8* local_ChrIns_field0x2c8 = (ChrIns_field0x2c8*)malloc_(sizeof(ChrIns_field0x2c8));
    return local_ChrIns_field0x2c8;
}

void free_ChrIns_field0x2c8(ChrIns_field0x2c8* to)
{
    free(to);
}


void copy_EntityThrowAnimationStatus(EntityThrowAnimationStatus* to, const EntityThrowAnimationStatus* from, StateTarget target)
{
    to->playerins_parent = from->playerins_parent;
    to->throw_paramdef = from->throw_paramdef;
    memcpy(&to->unk_18, &from->unk_18, 0x40);

    if (to->throwSelfEsc == NULL && from->throwSelfEsc != NULL)
    {
        switch (target) {
        case StateTarget::ToGame:
            to->throwSelfEsc = (ThrowSelfEsc*)Game::game_malloc(sizeof(ThrowSelfEsc), 8, *(uint64_t*)Game::internal_heap_2);
            break;
        case StateTarget::ToLocal:
        case StateTarget::Copy:
            to->throwSelfEsc = init_ThrowSelfEsc();
            break;
        }
    }
    if (to->throwSelfEsc != NULL && from->throwSelfEsc == NULL)
    {
        switch (target)
        {
        case StateTarget::ToGame:
            Game::game_free(to->throwSelfEsc);
            break;
        case StateTarget::ToLocal:
        case StateTarget::Copy:
            free_ThrowSelfEsc(to->throwSelfEsc);
            break;
        }
        to->throwSelfEsc = NULL;
    }
    if (to->throwSelfEsc != NULL && from->throwSelfEsc != NULL)
    {
        copy_ThrowSelfEsc(to->throwSelfEsc, from->throwSelfEsc);
    }

    memcpy(&to->unk_60, &from->unk_60, 0x50);
}

EntityThrowAnimationStatus* init_EntityThrowAnimationStatus()
{
    EntityThrowAnimationStatus* local_EntityThrowAnimationStatus = (EntityThrowAnimationStatus*)malloc_(sizeof(EntityThrowAnimationStatus));
    local_EntityThrowAnimationStatus->throwSelfEsc = NULL;
    return local_EntityThrowAnimationStatus;
}

void free_EntityThrowAnimationStatus(EntityThrowAnimationStatus* to)
{
    if (to->throwSelfEsc != NULL)
    {
        free(to->throwSelfEsc);
    }
    free(to);
}


void copy_AttackInfo(AttackInfo* to, const AttackInfo* from, StateTarget target)
{
    memcpy(to->data_0, from->data_0, sizeof(to->data_0));
    //these point at the two characters, which outlive the session, so just read/write the pointers themselves
    to->attacker = from->attacker;
    to->defender = from->defender;
    to->attacker_handle = from->attacker_handle;
    memcpy(to->data_1, from->data_1, sizeof(to->data_1));
}

AttackInfo* init_AttackInfo()
{
    AttackInfo* local_AttackInfo = (AttackInfo*)malloc_(sizeof(AttackInfo));
    return local_AttackInfo;
}

void free_AttackInfo(AttackInfo* to)
{
    free(to);
}

void copy_ThrowSelfEsc(ThrowSelfEsc* to, const ThrowSelfEsc* from)
{
    memcpy(&to->m_cycleTime, &from->m_cycleTime, 0x18);
}

ThrowSelfEsc* init_ThrowSelfEsc()
{
    ThrowSelfEsc* local_ThrowSelfEsc = (ThrowSelfEsc*)malloc_(sizeof(ThrowSelfEsc));
    return local_ThrowSelfEsc;
}

void free_ThrowSelfEsc(ThrowSelfEsc* to)
{
    free(to);
}


void copy_QwcSpEffectEquipCtrl(QwcSpEffectEquipCtrl* to, const QwcSpEffectEquipCtrl* from)
{
    //we allow up to a max of 64 speffects
    if (from->arry_len > 64)
    {
        FATALERROR("Got %d number of speffects for QwcSpEffectEquipCtrl->arry. Only support a max of 64.");
    }
    to->arry_len = from->arry_len;
    for (size_t i = 0; i < from->arry_len; i++)
    {
        to->arry[i] = from->arry[i];
    }
    to->unk_24 = from->unk_24;
    to->unk_28 = from->unk_28;
    to->unk_2c = from->unk_2c;
}

QwcSpEffectEquipCtrl* init_QwcSpEffectEquipCtrl()
{
    QwcSpEffectEquipCtrl* local_QwcSpEffectEquipCtrl = (QwcSpEffectEquipCtrl*)malloc_(sizeof(QwcSpEffectEquipCtrl));
    uint32_t* local_QwcSpEffectEquipCtrl_arry = (uint32_t*)malloc_(sizeof(uint32_t) * 64);

    local_QwcSpEffectEquipCtrl->arry = local_QwcSpEffectEquipCtrl_arry;

    return local_QwcSpEffectEquipCtrl;
}

void free_QwcSpEffectEquipCtrl(QwcSpEffectEquipCtrl* to)
{
    free(to->arry);

    free(to);
}


void copy_SpecialEffect(SpecialEffect* to, const SpecialEffect* from, StateTarget target)
{
    copy_SpecialEffect_Info(to->specialEffect_Info, from->specialEffect_Info, target);
    to->speffectIsBeingRun = from->speffectIsBeingRun;
    memcpy(to->unk_11, from->unk_11, sizeof(to->unk_11));
    to->unk_14 = from->unk_14;
    to->flags = from->flags;
    to->unk_24 = from->unk_24;
    to->debugActivateSpEffect = from->debugActivateSpEffect;
    to->unk_34 = from->unk_34;
}

SpecialEffect* init_SpecialEffect()
{
    SpecialEffect* local_SpecialEffect = (SpecialEffect*)malloc_(sizeof(SpecialEffect));

    local_SpecialEffect->specialEffect_Info = init_SpecialEffect_Info();

    return local_SpecialEffect;
}

void free_SpecialEffect(SpecialEffect* to)
{
    free_SpecialEffect_Info(to->specialEffect_Info);

    free(to);
}

static const size_t max_preallocated_SpecialEffect_Info = 64;



void copy_SpecialEffect_Info(SpecialEffect_Info* to, const SpecialEffect_Info* from, StateTarget target)
{
    if (target != StateTarget::ToGame)
    {
        size_t to_index = 0;
        while (from)
        {
            if (to_index >= max_preallocated_SpecialEffect_Info)
            {
                FATALERROR("Unable to recursivly copy SpecialEffect_Info from the game. Out of space.");
                break;
            }
            memcpy(to->data_0, from->data_0, sizeof(to->data_0));
            to->paramRowBytes = from->paramRowBytes;

            if (from->next != NULL)
            {
                to->next = (SpecialEffect_Info*)((uint64_t)(to) + sizeof(SpecialEffect_Info));
            }
            else
            {
                to->next = NULL;
            }
            //don't need to handle prev since it should just be as expected

            from = from->next;
            to = (SpecialEffect_Info*)((uint64_t)(to) + sizeof(SpecialEffect_Info));
            to_index += 1;
        }
    }
    else
    {
        while (from)
        {
            memcpy(to->data_0, from->data_0, sizeof(to->data_0));
            to->paramRowBytes = from->paramRowBytes;

            //handle if the game's list isn't long enough, and we need to alloc more slots
            if (from->next != NULL && to->next == NULL)
            {
                //This warning is invalid since game_malloc cannot return null
                #pragma warning(push)
                #pragma warning(disable:6011)
                to->next = (SpecialEffect_Info*)Game::game_malloc(sizeof(SpecialEffect_Info), 8, *(uint64_t*)Game::internal_heap_3);
                to->next->next = NULL;
                to->next->prev = to;
                #pragma warning(pop)
            }

            //handle if the game's list is too long, and we need to free it's extra slots
            if (from->next == NULL && to->next != NULL)
            {
                SpecialEffect_Info* entry_to_free = to->next;
                to->next = NULL;
                while (entry_to_free)
                {
                    SpecialEffect_Info* next = entry_to_free->next;
                    Game::game_free_alt(entry_to_free);
                    entry_to_free = next;
                }
                break;
            }

            from = from->next;
            to = to->next;
        }
    }
}

SpecialEffect_Info* init_SpecialEffect_Info()
{
    //this is a linked list, so pre-allocate a max of 64 in the list for speffects
    SpecialEffect_Info* local_SpecialEffect_Info = (SpecialEffect_Info*)malloc_(sizeof(SpecialEffect_Info)*max_preallocated_SpecialEffect_Info);

    return local_SpecialEffect_Info;
}

void free_SpecialEffect_Info(SpecialEffect_Info* to)
{
    free(to);
}


//The solver's hkReferencedObject header (vtable, size and refcount) is not state
static const size_t FootPlacementIkSolver_header = 0x10;

//Game-side FootIKs only exist for player characters, so either side may be missing
static void copy_FootIK(FootIK* to, const FootIK* from, StateTarget target)
{
    switch (target)
    {
    case StateTarget::ToLocal:
        to->saved_present = from != NULL;
        if (from == NULL)
        {
            return;
        }
        memcpy(to, from, FootIK_size);
        if (from->footPlacementIkSolver != NULL)
        {
            memcpy(to->saved_solver, from->footPlacementIkSolver, FootPlacementIkSolver_size);
        }
        break;
    case StateTarget::ToGame:
        //a character builds its FootIKs and their solvers once, so a different solver means this snapshot is not of this FootIK
        if (to == NULL || !from->saved_present || to->footPlacementIkSolver != from->footPlacementIkSolver)
        {
            return;
        }
        memcpy(to, from, FootIK_size);
        if (to->footPlacementIkSolver != NULL)
        {
            memcpy((uint8_t*)to->footPlacementIkSolver + FootPlacementIkSolver_header,
                   from->saved_solver + FootPlacementIkSolver_header,
                   FootPlacementIkSolver_size - FootPlacementIkSolver_header);
        }
        break;
    case StateTarget::Copy:
        memcpy(to, from, sizeof(FootIK));
        break;
    }
}

void copy_PlayerCtrl(PlayerCtrl* to, const PlayerCtrl* from, StateTarget target)
{
    copy_ChrCtrl(&to->chrCtrl, &from->chrCtrl, target);
    memcpy(&to->unk_300, &from->unk_300, 8);
    copy_TurnAnim(to->turnAnim, from->turnAnim);
    copy_ArrowTurnAnim(to->arrowTurnAnim, from->arrowTurnAnim);
    copy_FootIK(to->footIK_right, from->footIK_right, target);
    copy_FootIK(to->footIK_left, from->footIK_left, target);
    memcpy(&to->unk_330, &from->unk_330, 8);
    memcpy(&to->movement_related_flags, &from->movement_related_flags, 24);
}

PlayerCtrl* init_PlayerCtrl()
{
    PlayerCtrl* local_PlayerCtrl = (PlayerCtrl*)malloc_(sizeof(PlayerCtrl));

    ChrCtrl* pChrCtrl = init_ChrCtrl();
    local_PlayerCtrl->chrCtrl = *pChrCtrl;
    free(pChrCtrl);
    local_PlayerCtrl->turnAnim = init_TurnAnim();
    local_PlayerCtrl->arrowTurnAnim = init_ArrowTurnAnim();
    local_PlayerCtrl->footIK_right = (FootIK*)malloc_(sizeof(FootIK));
    local_PlayerCtrl->footIK_left = (FootIK*)malloc_(sizeof(FootIK));

    return local_PlayerCtrl;
}

void free_PlayerCtrl(PlayerCtrl* to)
{
    free_ChrCtrl(&to->chrCtrl, false);
    free_TurnAnim(to->turnAnim, true);
    free_ArrowTurnAnim(to->arrowTurnAnim);
    free(to->footIK_right);
    free(to->footIK_left);

    free(to);
}


void copy_ArrowTurnAnim(ArrowTurnAnim* to, const ArrowTurnAnim* from)
{
    copy_TurnAnim(&to->turnAnim, &from->turnAnim);
    copy_SpinJoint(to->joint_spine_2, from->joint_spine_2);
    copy_SpinJoint(to->joint_spine1_2, from->joint_spine1_2);
    memcpy(&to->unk_1b8, &from->unk_1b8, 8);
}

ArrowTurnAnim* init_ArrowTurnAnim()
{
    ArrowTurnAnim* local_ArrowTurnAnim = (ArrowTurnAnim*)malloc_(sizeof(ArrowTurnAnim));

    TurnAnim* pTurnAnim = init_TurnAnim();
    local_ArrowTurnAnim->turnAnim = *pTurnAnim;
    free(pTurnAnim);
    local_ArrowTurnAnim->joint_spine_2 = init_SpinJoint();
    local_ArrowTurnAnim->joint_spine1_2 = init_SpinJoint();

    return local_ArrowTurnAnim;
}

void free_ArrowTurnAnim(ArrowTurnAnim* to)
{
    free_TurnAnim(&to->turnAnim, false);
    free_SpinJoint(to->joint_spine_2);
    free_SpinJoint(to->joint_spine1_2);

    free(to);
}


void copy_SpinJoint(SpinJoint* to, const SpinJoint* from)
{
    to->unk_8 = from->unk_8;
    memcpy(&to->spin_bone_index, &from->spin_bone_index, 96);
    memcpy(&to->disableUpdate, &from->disableUpdate, 8);
}

SpinJoint* init_SpinJoint()
{
    SpinJoint* local_SpinJoint = (SpinJoint*)malloc_(sizeof(SpinJoint));
    return local_SpinJoint;
}

void free_SpinJoint(SpinJoint* to)
{
    free(to);
}


void copy_TurnAnim(TurnAnim* to, const TurnAnim* from)
{
    to->unk_8 = from->unk_8;
    memcpy(&to->turnL, &from->turnL, 0x28);
    copy_SpinJoint(to->joint_UpperRoot, from->joint_UpperRoot);
    copy_SpinJoint(to->joint_LowerRoot, from->joint_LowerRoot);
    copy_SpinJoint(to->joint_spine1_1, from->joint_spine1_1);
    copy_SpinJoint(to->joint_spine_1, from->joint_spine_1);
    copy_SpinJoint(to->joint_master, from->joint_master);
    memcpy(&to->unk_70, &from->unk_70, 0x120);
    to->unk_198 = from->unk_198;
}

TurnAnim* init_TurnAnim()
{
    TurnAnim* local_TurnAnim = (TurnAnim*)malloc_(sizeof(TurnAnim));

    local_TurnAnim->joint_UpperRoot = init_SpinJoint();
    local_TurnAnim->joint_LowerRoot = init_SpinJoint();
    local_TurnAnim->joint_spine1_1 = init_SpinJoint();
    local_TurnAnim->joint_spine_1 = init_SpinJoint();
    local_TurnAnim->joint_master = init_SpinJoint();

    return local_TurnAnim;
}

void free_TurnAnim(TurnAnim* to, bool freeself)
{
    free_SpinJoint(to->joint_UpperRoot);
    free_SpinJoint(to->joint_LowerRoot);
    free_SpinJoint(to->joint_spine1_1);
    free_SpinJoint(to->joint_spine_1);
    free_SpinJoint(to->joint_master);

    if (freeself)
    {
        free(to);
    }
}



/* ---------------- FrpgRagdollIns ------------------ */

//The hkaPose the character's animation is mapped into before the bodies are keyframed to it. Its arrays are as long as the ragdoll
//skeleton, so only that many entries are copied; a local copy's arrays are fixed size and the rest of them is never read.
static void copy_FrpgRagdollIns_pose(ChrCtrl_AnimationQueue_field0x20* to, const ChrCtrl_AnimationQueue_field0x20* from)
{
    if (from->field0x8_len > FRPGRAGDOLL_MAX_BONES || from->field0x18_len > FRPGRAGDOLL_MAX_BONES ||
        from->field0x28_len > FRPGRAGDOLL_MAX_BONES)
    {
        FATALERROR("copy_FrpgRagdollIns: the ragdoll pose holds %u local and %u model transforms, only %u are supported",
            from->field0x8_len, from->field0x18_len, FRPGRAGDOLL_MAX_BONES);
    }
    memcpy(to->field0x8, from->field0x8, (size_t)from->field0x8_len * 0x30);
    to->field0x8_len = from->field0x8_len;
    memcpy(to->field0x18, from->field0x18, (size_t)from->field0x18_len * 0x30);
    to->field0x18_len = from->field0x18_len;
    memcpy(to->field0x28, from->field0x28, (size_t)from->field0x28_len * sizeof(uint32_t));
    to->field0x28_len = from->field0x28_len;
    to->unk_38 = from->unk_38;
    to->unk_48 = from->unk_48;
    to->unk_4c = from->unk_4c;
}

void copy_FrpgRagdollIns(FrpgRagdollIns* to, FrpgRagdollIns* from, StateTarget target)
{
    //the game object owns the ragdoll instance; a local copy has none, and holds the bodies' motions by value instead
    hkaRagdollInstance* instance = target == StateTarget::ToGame ? to->ragdollInstance : from->ragdollInstance;
    uint32_t bodies = from->saved_body_count;
    uint32_t bones = from->saved_bone_count;
    if (target != StateTarget::Copy)
    {
        if (instance == NULL || instance->m_skeleton == NULL)
        {
            FATALERROR("copy_FrpgRagdollIns: the ragdoll has no instance");
        }
        bodies = instance->m_rigidBodies_len;
        bones = instance->m_skeleton->m_bones_len;
        if (bodies > FRPGRAGDOLL_MAX_BODIES || bones > FRPGRAGDOLL_MAX_BONES)
        {
            FATALERROR("copy_FrpgRagdollIns: the ragdoll has %u bodies and %u bones, only %u and %u are supported",
                bodies, bones, FRPGRAGDOLL_MAX_BODIES, FRPGRAGDOLL_MAX_BONES);
        }
        if (target == StateTarget::ToGame && (bodies != from->saved_body_count || bones != from->saved_bone_count))
        {
            FATALERROR("copy_FrpgRagdollIns: the ragdoll had %u bodies and %u bones when it was saved, it has %u and %u now",
                from->saved_body_count, from->saved_bone_count, bodies, bones);
        }
    }
    if (from->unk_100_array_len != 0)
    {
        FATALERROR("copy_FrpgRagdollIns: the ragdoll's 0x100 array holds %u entries, which rollback does not restore",
            from->unk_100_array_len);
    }

    copy_FrpgPhysIns(&to->base, &from->base, target);
    to->unk_68 = from->unk_68;
    to->unk_6c = from->unk_6c;
    to->unk_70 = from->unk_70;
    to->mode = from->mode;
    to->target_mode = from->target_mode;
    to->unk_88 = from->unk_88;
    to->update_interval = from->update_interval;
    to->update_accumulator = from->update_accumulator;
    to->unk_94 = from->unk_94;
    memcpy(to->unk_98, from->unk_98, sizeof(to->unk_98));
    memcpy(to->unk_a0, from->unk_a0, sizeof(to->unk_a0));
    to->blend_time_left = from->blend_time_left;
    to->unk_b4 = from->unk_b4;
    to->unk_b8 = from->unk_b8;
    to->unk_bc = from->unk_bc;
    to->unk_c0 = from->unk_c0;
    to->unk_c4 = from->unk_c4;
    to->unk_d8 = from->unk_d8;
    to->unk_dc = from->unk_dc;
    memcpy(to->target_position, from->target_position, sizeof(to->target_position));
    memcpy(to->unk_120, from->unk_120, sizeof(to->unk_120));
    memcpy(to->unk_130, from->unk_130, sizeof(to->unk_130));
    to->unk_180 = from->unk_180;
    to->unk_184 = from->unk_184;

    memcpy(to->body_flags, from->body_flags, bodies);
    memcpy(to->bone_flags, from->bone_flags, bones);
    copy_FrpgRagdollIns_pose(to->pose, from->pose);

    //the bodies: the game object reads and writes its own, a local copy holds their motions in index order. Their AABBs are
    //recomputed by copy_FrpgHavokManImp, which runs after every owner has been restored.
    if (target == StateTarget::ToGame)
    {
        for (uint32_t i = 0; i < bodies; i++)
        {
            copy_hkpEntity_motion(instance->m_rigidBodies[i], &from->saved_body_motions[i]);
        }
    }
    else
    {
        for (uint32_t i = 0; i < bodies; i++)
        {
            to->saved_body_motions[i] = target == StateTarget::ToLocal ? instance->m_rigidBodies[i]->m_motion
                                                                      : from->saved_body_motions[i];
        }
        to->saved_body_count = bodies;
        to->saved_bone_count = bones;
    }
}

FrpgRagdollIns* init_FrpgRagdollIns()
{
    FrpgRagdollIns* local_FrpgRagdollIns = (FrpgRagdollIns*)malloc_(sizeof(FrpgRagdollIns));

    local_FrpgRagdollIns->pose = init_ChrCtrl_AnimationQueue_field0x20();
    local_FrpgRagdollIns->body_flags = (uint8_t*)malloc_(FRPGRAGDOLL_MAX_BODIES);
    local_FrpgRagdollIns->bone_flags = (uint8_t*)malloc_(FRPGRAGDOLL_MAX_BONES);
    local_FrpgRagdollIns->saved_body_motions = (hkpMotion*)malloc_(sizeof(hkpMotion) * FRPGRAGDOLL_MAX_BODIES);

    return local_FrpgRagdollIns;
}

void free_FrpgRagdollIns(FrpgRagdollIns* to)
{
    free_ChrCtrl_AnimationQueue_field0x20(to->pose);
    free(to->body_flags);
    free(to->bone_flags);
    free(to->saved_body_motions);

    free(to);
}

void copy_ChrCtrl(ChrCtrl* to, const ChrCtrl* from, StateTarget target)
{
    to->unk_8 = from->unk_8;
    copy_ChrCtrl_AnimationQueue(to->animationQueue, from->animationQueue, target);
    copy_AnimationMediator(to->animationMediator, from->animationMediator);
    copy_HavokChara(to->havokChara, from->havokChara, target);
    if ((target == StateTarget::ToGame ? to->ragdollIns : from->ragdollIns) == NULL)
    {
        FATALERROR("copy_ChrCtrl: the character has no ragdoll");
    }
    copy_FrpgRagdollIns(to->ragdollIns, from->ragdollIns, target);
    copy_ActionCtrl(to->actionctrl, from->actionctrl, target);
    to->unk_80 = from->unk_80;
    memcpy(&to->unk_90, &from->unk_90, 0x118);
    copy_WalkAnim_Twist(to->walkAnim_Twist, from->walkAnim_Twist, target);
    memcpy(&to->movement_enabled, &from->movement_enabled, 0xe0);
    memcpy(&to->MapHitDisableDebugging, &from->MapHitDisableDebugging, 0x60);
}

ChrCtrl* init_ChrCtrl()
{
    ChrCtrl* local_ChrCtrl = (ChrCtrl*)malloc_(sizeof(ChrCtrl));

    local_ChrCtrl->animationQueue = init_ChrCtrl_AnimationQueue();
    local_ChrCtrl->animationMediator = init_AnimationMediator();
    local_ChrCtrl->havokChara = init_HavokChara();
    local_ChrCtrl->ragdollIns = init_FrpgRagdollIns();
    local_ChrCtrl->actionctrl = init_ActionCtrl();
    local_ChrCtrl->walkAnim_Twist = init_WalkAnim_Twist();

    return local_ChrCtrl;
}

void free_ChrCtrl(ChrCtrl* to, bool freeself)
{
    free_ChrCtrl_AnimationQueue(to->animationQueue);
    free_AnimationMediator(to->animationMediator);
    free_HavokChara(to->havokChara);
    free_FrpgRagdollIns(to->ragdollIns);
    free_ActionCtrl(to->actionctrl);
    free_WalkAnim_Twist(to->walkAnim_Twist);

    if (freeself)
    {
        free(to);
    }
}


void copy_WalkAnim_Twist(WalkAnim_Twist* to, const WalkAnim_Twist* from, StateTarget target)
{
    to->unk_8 = from->unk_8;
    memcpy(&to->walkF, &from->walkF, 0x1b8);
    memcpy(&to->unk_1d8, &from->unk_1d8, 16);
    copy_SpinJoint(to->Upper_Root_Joint, from->Upper_Root_Joint);
    copy_SpinJoint(to->master_joint, from->master_joint);
    copy_SpinJoint(to->neck_joint, from->neck_joint);
    memcpy(&to->turn_lower_body, &from->turn_lower_body, 0x28);
    copy_WalkAnim_Twist_Field0x228Elem(&to->walkAnim_Twist_Field0x228Elem, &from->walkAnim_Twist_Field0x228Elem, target);
    memcpy(&to->unk_258, &from->unk_258, 0x48);
}

WalkAnim_Twist* init_WalkAnim_Twist()
{
    WalkAnim_Twist* local_WalkAnim_Twist = (WalkAnim_Twist*)malloc_(sizeof(WalkAnim_Twist));

    local_WalkAnim_Twist->Upper_Root_Joint = init_SpinJoint();
    local_WalkAnim_Twist->master_joint = init_SpinJoint();
    local_WalkAnim_Twist->neck_joint = init_SpinJoint();
    WalkAnim_Twist_Field0x228Elem* pWalkAnim_Twist_Field0x228Elem = init_WalkAnim_Twist_Field0x228Elem();
    local_WalkAnim_Twist->walkAnim_Twist_Field0x228Elem = *pWalkAnim_Twist_Field0x228Elem;
    free(pWalkAnim_Twist_Field0x228Elem);

    return local_WalkAnim_Twist;
}

void free_WalkAnim_Twist(WalkAnim_Twist* to)
{
    free_SpinJoint(to->Upper_Root_Joint);
    free_SpinJoint(to->master_joint);
    free_SpinJoint(to->neck_joint);
    free_WalkAnim_Twist_Field0x228Elem(&to->walkAnim_Twist_Field0x228Elem, false);

    free(to);
}


void copy_WalkAnim_Twist_Field0x228Elem(WalkAnim_Twist_Field0x228Elem* to, const WalkAnim_Twist_Field0x228Elem* from, StateTarget target)
{
    to->field0x10_cap = from->field0x10_cap;
    to->unk = from->unk;
    to->field0x10_len = from->field0x10_len;
    if (to->field0x10_cap > 8)
    {
        FATALERROR("WalkAnim_Twist_Field0x228Elem->field0x10_cap is %d, max supported is 8 entries", to->field0x10_cap);
    }

    if (to->field0x10_cap > 0 && to->field0x10 == NULL)
    {
        //need to manually alloc the array for the game
        if (target == StateTarget::ToGame)
        {
            to->field0x10 = (WalkAnim_Twist_Field0x228Elem_field0x10elem**)(*(falloc*)*(uint64_t*)(*((uint64_t*)to->padding_1[0]) + 0x50))(to->padding_1[0], (to->field0x10_cap) * 8, 8);
            memset(to->field0x10, 0, to->field0x10_cap * 8);
        }
        else
        {
            FATALERROR("Why is the local WalkAnim_Twist_Field0x228Elem->field0x10 null");
        }
    }

    //this array is allocated and also pre-populated with pointers in it's entries
    for (size_t i = 0; i < to->field0x10_cap; i++)
    {
        if (from->field0x10[i] == NULL && to->field0x10[i] != NULL)
        {
            if (target != StateTarget::ToGame)
            {
                free(to->field0x10[i]);
            }
            to->field0x10[i] = NULL;
        }
        if (to->field0x10[i] == NULL && from->field0x10[i] != NULL)
        {
            //need to manually alloc the entry for the game
            if (target == StateTarget::ToGame)
            {
                to->field0x10[i] = (WalkAnim_Twist_Field0x228Elem_field0x10elem*)(*(falloc*)*(uint64_t*)(*((uint64_t*)to->padding_1[0]) + 0x50))(to->padding_1[0], 4 * 4, 4);
            }
            else
            {
                to->field0x10[i] = (WalkAnim_Twist_Field0x228Elem_field0x10elem*)malloc_(sizeof(WalkAnim_Twist_Field0x228Elem_field0x10elem));
            }
        }
        if (to->field0x10[i] != NULL && from->field0x10[i] != NULL)
        {
            copy_WalkAnim_Twist_Field0x228Elem_field0x10elem(to->field0x10[i], from->field0x10[i]);
        }
    }
}

WalkAnim_Twist_Field0x228Elem* init_WalkAnim_Twist_Field0x228Elem()
{
    WalkAnim_Twist_Field0x228Elem* local_WalkAnim_Twist_Field0x228Elem = (WalkAnim_Twist_Field0x228Elem*)malloc_(sizeof(WalkAnim_Twist_Field0x228Elem));

    local_WalkAnim_Twist_Field0x228Elem->field0x10 = (WalkAnim_Twist_Field0x228Elem_field0x10elem**)malloc_(sizeof(WalkAnim_Twist_Field0x228Elem_field0x10elem*) * 8);
    for (size_t i = 0; i < 8; i++)
    {
        local_WalkAnim_Twist_Field0x228Elem->field0x10[i] = (WalkAnim_Twist_Field0x228Elem_field0x10elem*)malloc_(sizeof(WalkAnim_Twist_Field0x228Elem_field0x10elem));
    }

    return local_WalkAnim_Twist_Field0x228Elem;
}

void free_WalkAnim_Twist_Field0x228Elem(WalkAnim_Twist_Field0x228Elem* to, bool freeself)
{
    for (size_t i = 0; i < 8; i++)
    {
        free(to->field0x10[i]);
    }
    free(to->field0x10);

    if (freeself)
    {
        free(to);
    }
}


void copy_WalkAnim_Twist_Field0x228Elem_field0x10elem(WalkAnim_Twist_Field0x228Elem_field0x10elem* to, const WalkAnim_Twist_Field0x228Elem_field0x10elem* from)
{
    to->unk_0 = from->unk_0;
    to->unk_4 = from->unk_4;
    to->unk_8 = from->unk_8;
    to->unk_c = from->unk_c;
}


void copy_ActionCtrl(ActionCtrl* to, const ActionCtrl* from, StateTarget target)
{
    to->unk_8 = from->unk_8;
    copy_ActionCtrl_0x30Substruct(&to->passive_state, &from->passive_state, target);
    copy_ActionCtrl_0x30Substruct(&to->active_state, &from->active_state, target);
    memcpy(&to->ezStatePassiveState, &from->ezStatePassiveState, 0x4d0);
    memcpy(&to->unk_548, &from->unk_548, 0x18);
}

ActionCtrl* init_ActionCtrl()
{
    ActionCtrl* local_ActionCtrl = (ActionCtrl*)malloc_(sizeof(ActionCtrl));

    local_ActionCtrl->passive_state.EzStateMachineImpl = init_EzState_detail_EzStateMachineImpl();
    local_ActionCtrl->active_state.EzStateMachineImpl = init_EzState_detail_EzStateMachineImpl();

    return local_ActionCtrl;
}

void free_ActionCtrl(ActionCtrl* to)
{
    free_EzState_detail_EzStateMachineImpl(to->passive_state.EzStateMachineImpl);
    free_EzState_detail_EzStateMachineImpl(to->active_state.EzStateMachineImpl);

    free(to);
}


void copy_ActionCtrl_0x30Substruct(ActionCtrl_0x30Substruct* to, const ActionCtrl_0x30Substruct* from, StateTarget target)
{
    copy_EzState_detail_EzStateMachineImpl(to->EzStateMachineImpl, from->EzStateMachineImpl, target);
    memcpy(&to->actionIsValid, &from->actionIsValid, 0x18);
}


void copy_EzState_detail_EzStateMachineImpl(EzState_detail_EzStateMachineImpl* to, const EzState_detail_EzStateMachineImpl* from, StateTarget target)
{
    memcpy(to->data_0, from->data_0, sizeof(to->data_0));

    if (from->unk2 != NULL) { FATALERROR("EzState_detail_EzStateMachineImpl->unk2 = %p, not null", from->unk2); }

    if (from->padding_unk3[1] != NULL) { FATALERROR("EzState_detail_EzStateMachineImpl->field0x38.arry = %p, not null", from->padding_unk3[1]); }

    copy_EzStateRegisterSet(&to->EzStateRegisterSet1, &from->EzStateRegisterSet1, target);

    if (from->unk4 != NULL) { FATALERROR("EzState_detail_EzStateMachineImpl->unk4 = %p, not null", from->unk4); }

    copy_EzStateRegisterSet(&to->EzStateRegisterSet2, &from->EzStateRegisterSet2, target);

    memcpy(to->data_1, from->data_1, sizeof(to->data_1));

    if (from->padding_MessageQueue[3] != NULL) { FATALERROR("EzState_detail_EzStateMachineImpl->MessageQueue.arry = %p, not null", from->padding_MessageQueue[3]); }

    memcpy(to->data_2, from->data_2, sizeof(to->data_2));
}

EzState_detail_EzStateMachineImpl* init_EzState_detail_EzStateMachineImpl()
{
    EzState_detail_EzStateMachineImpl* local_EzState_detail_EzStateMachineImpl = (EzState_detail_EzStateMachineImpl*)malloc_(sizeof(EzState_detail_EzStateMachineImpl));

    EzStateRegisterSet* local_EzStateRegisterSet = init_EzStateRegisterSet();
    local_EzState_detail_EzStateMachineImpl->EzStateRegisterSet1 = *local_EzStateRegisterSet;
    free(local_EzStateRegisterSet);

    local_EzStateRegisterSet = init_EzStateRegisterSet();
    local_EzState_detail_EzStateMachineImpl->EzStateRegisterSet2 = *local_EzStateRegisterSet;
    free(local_EzStateRegisterSet);

    return local_EzState_detail_EzStateMachineImpl;
}

void free_EzState_detail_EzStateMachineImpl(EzState_detail_EzStateMachineImpl* to)
{
    free_EzStateRegisterSet(&to->EzStateRegisterSet1, false);
    free_EzStateRegisterSet(&to->EzStateRegisterSet2, false);

    free(to);
}


void copy_EzStateRegisterSet(EzStateRegisterSet* to, const EzStateRegisterSet* from, StateTarget target)
{
    if (target != StateTarget::ToGame && from->arry_cur != NULL && from->arry != NULL)
    {
        size_t arry_size = (from->arry_cur - (uint64_t)from->arry) / sizeof(EzStateRegister);
        if (arry_size != 8)
        {
            FATALERROR("EzStateRegisterSet (%p) has a size of %d, not 8", from, arry_size);
        }
    }
    if (from->arry == NULL)
    {
        FATALERROR("EzStateRegisterSet->arry is null");
    }
    for (size_t i = 0; i < 8; i++)
    {
        memcpy(to->arry[i].data_0, from->arry[i].data_0, sizeof(EzStateRegister));
    }
    //don't need to save arry_cur and end, since they shouldn't change
}

EzStateRegisterSet* init_EzStateRegisterSet()
{
    EzStateRegisterSet* local_EzStateRegisterSet = (EzStateRegisterSet*)malloc_(sizeof(EzStateRegisterSet));

    //array size is const 8
    local_EzStateRegisterSet->arry = (EzStateRegister*)malloc_(8 * sizeof(EzStateRegister));

    return local_EzStateRegisterSet;
}

void free_EzStateRegisterSet(EzStateRegisterSet* to, bool freeself)
{
    free(to->arry);

    if (freeself)
    {
        free(to);
    }
}


void copy_HavokChara(HavokChara* to, const HavokChara* from, StateTarget target)
{
    memcpy(&to->RotAngleUnkWep, &from->RotAngleUnkWep, 0x38);
    copy_hkpCharacterProxy(to->char_proxy, from->char_proxy, target);
    //the two collision phantoms belong to the HavokChara. copy_FrpgHavokManImp moves their broadphase entries afterwards,
    //once every owner has been restored
    if (target == StateTarget::ToLocal)
    {
        copy_SavedHavokPhantom(&to->saved_phantom_1, from->physShapePhantomIns_1);
        copy_SavedHavokPhantom(&to->saved_phantom_2, from->physShapePhantomIns_2);
        copy_SavedHavokPhantom(&to->saved_proxy_phantom, (const hkpSimpleShapePhantom*)from->char_proxy->HkpSimpleShapePhantom);
    }
    else if (target == StateTarget::ToGame)
    {
        copy_SavedHavokPhantom(to->physShapePhantomIns_1, &from->saved_phantom_1);
        copy_SavedHavokPhantom(to->physShapePhantomIns_2, &from->saved_phantom_2);
        copy_SavedHavokPhantom((hkpSimpleShapePhantom*)to->char_proxy->HkpSimpleShapePhantom, &from->saved_proxy_phantom);
    }
    else
    {
        to->saved_phantom_1 = from->saved_phantom_1;
        to->saved_phantom_2 = from->saved_phantom_2;
        to->saved_proxy_phantom = from->saved_proxy_phantom;
    }
    memcpy(&to->unk_60, &from->unk_60, 0x98);
    memcpy(&to->unk_100, &from->unk_100, 0xe8);
    copy_map_part_link(&to->hitIns, from->hitIns, target);
    memcpy(&to->unk_1f0, &from->unk_1f0, 0x58);
    memcpy(&to->unk_258, &from->unk_258, 0x38);
}

HavokChara* init_HavokChara()
{
    HavokChara* local_HavokChara = (HavokChara*)malloc_(sizeof(HavokChara));
    local_HavokChara->hitIns = NULL;

    local_HavokChara->char_proxy = init_hkpCharacterProxy(StateTarget::ToLocal);

    return local_HavokChara;
}

void free_HavokChara(HavokChara* to)
{
    free_hkpCharacterProxy(to->char_proxy);

    free(to);
}

//m_manifold is an hkArray owned by Havok on the game side and by us on a snapshot. Copying it means
//moving the CONTENTS, never the pointer: the game reallocates and frees its own buffer.
//
//On the way back into the game we can only write into the buffer Havok already has -- growing an
//hkArray needs Havok's allocator, and handing it storage of ours would mean fighting its ownership
//flags. In practice this is not a limitation: the manifold holds a handful of contacts and hkArray
//capacity only ever grows, so the live capacity is >= the saved length except in the first frames
//after a character spawns. If it ever is not, stop: restoring a truncated contact set would be a desync
//that looks like a physics bug.
static void copy_hkpCharacterProxy_manifold(hkpCharacterProxy* to, const hkpCharacterProxy* from, StateTarget target)
{
    const int32_t n = from->m_manifold_len;

    if (target == StateTarget::ToGame)
    {
        const uint32_t live_cap = to->m_manifold_cap & HKARRAY_CAPACITY_MASK;
        if (n > 0 && (to->m_manifold == NULL || live_cap < (uint32_t)n))
        {
            FATALERROR("copy_hkpCharacterProxy: cannot restore %d manifold contacts, live capacity is %u", n, live_cap);
        }
        if (n > 0)
        {
            memcpy(to->m_manifold, from->m_manifold, (size_t)n * sizeof(hkpRootCdPoint));
        }
        to->m_manifold_len = n;
        return;
    }

    //ToLocal / Copy: `to` is one of our snapshots, so we own its buffer outright.
    if ((uint32_t)n > to->m_manifold_cap)
    {
        to->m_manifold = (hkpRootCdPoint*)realloc_(to->m_manifold, (size_t)n * sizeof(hkpRootCdPoint));
        to->m_manifold_cap = (uint32_t)n;
    }
    if (n > 0)
    {
        memcpy(to->m_manifold, from->m_manifold, (size_t)n * sizeof(hkpRootCdPoint));
    }
    to->m_manifold_len = n;
}

//CharacterProxy is not in hkpWorld, it's handled by game code. So we can save/restore it from the Chr
void copy_hkpCharacterProxy(hkpCharacterProxy* to, const hkpCharacterProxy* from, StateTarget target)
{
    to->unk_8 = from->unk_8;
    to->unk_c = from->unk_c;
    copy_hkpCharacterProxy_manifold(to, from, target);
    memcpy(&to->m_velocity, &from->m_velocity, 0x20);

    //the phantom lives as long as the character, so a load leaves the live pointer alone
    if (target != StateTarget::ToGame)
    {
        to->HkpSimpleShapePhantom = from->HkpSimpleShapePhantom;
    }

    memcpy(&to->m_dynamicFriction, &from->m_dynamicFriction, 0x40);
    memcpy(&to->m_maxSlopeCosine, &from->m_maxSlopeCosine, 24);
}

hkpCharacterProxy* init_hkpCharacterProxy(StateTarget target)
{
    if (target != StateTarget::ToGame)
    {
        hkpCharacterProxy* local_hkpCharacterProxy = (hkpCharacterProxy*)malloc_(sizeof(hkpCharacterProxy));
        return local_hkpCharacterProxy;
    }
    else
    {
        FATALERROR("in-game alloc hkpCharacterProxy");
    }
}

void free_hkpCharacterProxy(hkpCharacterProxy* to)
{
    free(to->m_manifold);
    free(to);
}


//A HitIns is a map collision part: a world object in WorldHitManImp's per-block arrays, shared by every character that
//stands on it. It is NOT part of a character. What a character owns is the link, i.e. which part: ChrIns::hitins_1 (the
//floor part), hitins_2 (the part of its first landing) and HavokChara::hitIns (what the floor cast last hit).
//
//WorldHitManImp: +0x1c area count, +0x20 areas (0x20 each: +0x10 block count, +0x18 blocks). WorldBlockHit (0x98):
//+0x8 -> block info (+0x20 block number), +0x48 part count, +0x50 parts (sizeof(HitIns) each).
static const uint64_t WorldHitManImp_ptr = 0x141c7a0b0;

template <typename F> static void for_each_map_part_block(F f)
{
    const uint8_t* man = *(const uint8_t* const*)WorldHitManImp_ptr;
    if (man == NULL)
    {
        return;
    }
    const uint8_t* areas = *(const uint8_t* const*)(man + 0x20);
    const int32_t area_count = *(const int32_t*)(man + 0x1c);
    for (int32_t a = 0; areas != NULL && a < area_count; a++)
    {
        const uint8_t* area = areas + (size_t)a * 0x20;
        const uint8_t* blocks = *(const uint8_t* const*)(area + 0x18);
        const int32_t block_count = *(const int32_t*)(area + 0x10);
        for (int32_t b = 0; blocks != NULL && b < block_count; b++)
        {
            const uint8_t* block = blocks + (size_t)b * 0x98;
            const uint8_t* info = *(const uint8_t* const*)(block + 0x8);
            HitIns* parts = *(HitIns* const*)(block + 0x50);
            const int32_t part_count = *(const int32_t*)(block + 0x48);
            if (info == NULL || parts == NULL || part_count <= 0)
            {
                continue;
            }
            if (f(*(const int32_t*)(info + 0x20), parts, part_count))
            {
                return;
            }
        }
    }
}

bool map_part_locate(const HitIns* part, int32_t* block, int32_t* index)
{
    *block = -1;
    *index = -1;
    if (part == NULL)
    {
        return true;
    }
    bool found = false;
    for_each_map_part_block([&](int32_t block_number, HitIns* parts, int32_t part_count)
    {
        if (part < parts || part >= parts + part_count || ((const uint8_t*)part - (const uint8_t*)parts) % sizeof(HitIns) != 0)
        {
            return false;
        }
        *block = block_number;
        *index = (int32_t)(part - parts);
        found = true;
        return true;
    });
    return found;
}

HitIns* map_part_resolve(int32_t block, int32_t index)
{
    HitIns* part = NULL;
    for_each_map_part_block([&](int32_t block_number, HitIns* parts, int32_t part_count)
    {
        if (block_number != block || index < 0 || index >= part_count)
        {
            return false;
        }
        part = parts + index;
        return true;
    });
    return part;
}

//Copy the hitIns as a pointer, since it links the collision of a map object not any player owned data
void copy_map_part_link(HitIns** to, HitIns* from, StateTarget target)
{
    *to = from;
}

//Every map part has a lo-res collision model and (sometimes) a hi-res one. Each frame the game decides what should be loaded
//The decision is made around the player, so two machines can hold different collision for the same part.
//A player that walks onto such a part stands on different geometry on each machine.
//Ask for both models of every part of every loaded block instead, which is the same request on every machine.
void map_parts_request_all_collision()
{
    for_each_map_part_block([&](int32_t block_number, HitIns* parts, int32_t part_count)
    {
        for (int32_t i = 0; i < part_count; i++)
        {
            parts[i].TargetBackreadState = (parts[i].unk_b0 & 8) != 0 ? 2 : 4;
        }
        return false;
    });
}


void copy_AnimationMediator(AnimationMediator* to, const AnimationMediator* from)
{
    for (int i = 0; i < 31; i++)
    {
        copy_AnimationMediatorStateEntry(&to->states_list[i], &from->states_list[i]);
    }
    copy_AnimationQueue(to->animationQueue, from->animationQueue);
    memcpy(&to->unk_1468, &from->unk_1468, 0x28);
}

AnimationMediator* init_AnimationMediator()
{
    AnimationMediator* local_AnimationMediator = (AnimationMediator*)malloc_(sizeof(AnimationMediator));

    for (int i = 0; i < 31; i++)
    {
        AnimationMediatorStateEntry* pAnimationMediatorStateEntry = init_AnimationMediatorStateEntry();
        local_AnimationMediator->states_list[i] = *pAnimationMediatorStateEntry;
        free(pAnimationMediatorStateEntry);
    }
    local_AnimationMediator->animationQueue = init_AnimationQueue();

    return local_AnimationMediator;
}

void free_AnimationMediator(AnimationMediator* to)
{
    for (int i = 0; i < 31; i++)
    {
        free_AnimationMediatorStateEntry(&to->states_list[i], false);
    }
    free_AnimationQueue(to->animationQueue);

    free(to);
}


void copy_AnimationMediatorStateEntry(AnimationMediatorStateEntry* to, const AnimationMediatorStateEntry* from)
{
    memcpy(&to->animationId, &from->animationId, 0x90);
    memcpy(to->data_1, from->data_1, sizeof(to->data_1));
}

AnimationMediatorStateEntry* init_AnimationMediatorStateEntry()
{
    AnimationMediatorStateEntry* local_AnimationMediatorStateEntry = (AnimationMediatorStateEntry*)malloc_(sizeof(AnimationMediatorStateEntry));
    return local_AnimationMediatorStateEntry;
}

void free_AnimationMediatorStateEntry(AnimationMediatorStateEntry* to, bool freeself)
{
    if (freeself)
    {
        free(to);
    }
}


void copy_ChrCtrl_AnimationQueue(ChrCtrl_AnimationQueue* to, const ChrCtrl_AnimationQueue* from, StateTarget target)
{
    //we allow up to a max of 32 ChrCtrl_AnimationQueueEntry entries in the array
    if (from->array_length > 32)
    {
        FATALERROR("Got %d number of ChrCtrl_AnimationQueueEntry entries for ChrCtrl_AnimationQueue->arry. Only support a max of 32.", from->array_length);
    }
    to->array_length = from->array_length;
    to->unk_4 = from->unk_4;
    for (size_t i = 0; i < from->array_length; i++)
    {
        copy_ChrCtrl_AnimationQueueEntry(&to->arry[i], &from->arry[i], target);
    }

    copy_ChrCtrl_AnimationQueue_field0x10(to->field0x10, from->field0x10);
    copy_hkaAnimatedSkeleton(to->HkaAnimatedSkeleton, from->HkaAnimatedSkeleton);
    copy_ChrCtrl_AnimationQueue_field0x20(to->field0x20, from->field0x20, target);
    memcpy(&to->genderSpecificAnimationOffset, &from->genderSpecificAnimationOffset, 0x10);
    memcpy(&to->unk_70, &from->unk_70, 0x10);
    to->unk_88 = from->unk_88;
    memcpy(&to->unk_a8, &from->unk_a8, 0x20);
    memcpy(&to->unk_d8, &from->unk_d8, 0x18);
}

ChrCtrl_AnimationQueue* init_ChrCtrl_AnimationQueue()
{
    ChrCtrl_AnimationQueue* local_ChrCtrl_AnimationQueue = (ChrCtrl_AnimationQueue*)malloc_(sizeof(ChrCtrl_AnimationQueue));
    ChrCtrl_AnimationQueueEntry* local_AnimationQueueEntry_Array = (ChrCtrl_AnimationQueueEntry*)malloc_(sizeof(ChrCtrl_AnimationQueueEntry) * 32);

    local_ChrCtrl_AnimationQueue->arry = local_AnimationQueueEntry_Array;
    for (size_t i = 0; i < 32; i++)
    {
        ChrCtrl_AnimationQueueEntry* local_AnimationQueueEntry = init_ChrCtrl_AnimationQueueEntry();
        local_ChrCtrl_AnimationQueue->arry[i] = *local_AnimationQueueEntry;
        free(local_AnimationQueueEntry);
    }
    local_ChrCtrl_AnimationQueue->field0x10 = init_ChrCtrl_AnimationQueue_field0x10();
    local_ChrCtrl_AnimationQueue->HkaAnimatedSkeleton = init_hkaAnimatedSkeleton();
    local_ChrCtrl_AnimationQueue->field0x20 = init_ChrCtrl_AnimationQueue_field0x20();

    return local_ChrCtrl_AnimationQueue;
}

void free_ChrCtrl_AnimationQueue(ChrCtrl_AnimationQueue* to)
{
    for (size_t i = 0; i < 32; i++)
    {
        free_ChrCtrl_AnimationQueueEntry(&to->arry[i], false);
    }
    free(to->arry);
    free_ChrCtrl_AnimationQueue_field0x10(to->field0x10);
    free_hkaAnimatedSkeleton(to->HkaAnimatedSkeleton);
    free_ChrCtrl_AnimationQueue_field0x20(to->field0x20);

    free(to);
}


void copy_ChrCtrl_AnimationQueue_field0x20(ChrCtrl_AnimationQueue_field0x20* to, const ChrCtrl_AnimationQueue_field0x20* from, StateTarget target)
{
    if (target != StateTarget::ToGame && from->padding_0 != NULL)
    {
        uint32_t field0x28_len = *(uint32_t*)(from->padding_0 + 0x30);
        if (field0x28_len != 61)
        {
            FATALERROR("ChrCtrl_AnimationQueue_field0x20 arrays are of size %d. Expected 61.", field0x28_len);
        }
    }
    memcpy(to->field0x8, from->field0x8, 0x30 * 64);
    memcpy(&to->field0x8_len, &from->field0x8_len, 8);
    memcpy(to->field0x18, from->field0x18, 0x30 * 64);
    memcpy(&to->field0x18_len, &from->field0x18_len, 8);
    memcpy(to->field0x28, from->field0x28, 4 * 64);
    memcpy(&to->field0x28_len, &from->field0x28_len, 0x10);
    memcpy(&to->unk_48, &from->unk_48, 8);
}

ChrCtrl_AnimationQueue_field0x20* init_ChrCtrl_AnimationQueue_field0x20()
{
    ChrCtrl_AnimationQueue_field0x20* local_ChrCtrl_AnimationQueue_field0x20 = (ChrCtrl_AnimationQueue_field0x20*)malloc_(sizeof(ChrCtrl_AnimationQueue_field0x20));

    //the lengths seem to be constant 64 (61 + 3)
    local_ChrCtrl_AnimationQueue_field0x20->field0x8 = malloc_(0x30 * 64);
    local_ChrCtrl_AnimationQueue_field0x20->field0x18 = malloc_(0x30 * 64);
    local_ChrCtrl_AnimationQueue_field0x20->field0x28 = (uint32_t*)malloc_(4 * 64);

    return local_ChrCtrl_AnimationQueue_field0x20;
}

void free_ChrCtrl_AnimationQueue_field0x20(ChrCtrl_AnimationQueue_field0x20* to)
{
    free(to->field0x8);
    free(to->field0x18);
    free(to->field0x28);

    free(to);
}

void copy_hkaAnimatedSkeleton(hkaAnimatedSkeleton* to, const hkaAnimatedSkeleton* from)
{
    to->unk_8 = from->unk_8;
    to->unk_c = from->unk_c;
    if (from->animCtrl_list_len > 32)
    {
        FATALERROR("Got %d number of hkaAnimatedSkeleton entries for hkaAnimatedSkeleton->animCtrl_list. Only support a max of 32.", from->animCtrl_list_len);
    }
    to->animCtrl_list_len = from->animCtrl_list_len;
    for (uint32_t i = 0; i < to->animCtrl_list_len; i++)
    {
        copy_hkaDefaultAnimationControl(to->animCtrl_list[i], from->animCtrl_list[i]);
    }
    to->data_1 = from->data_1;
    to->unk_38 = from->unk_38;
    to->unk_3c = from->unk_3c;
}

hkaAnimatedSkeleton* init_hkaAnimatedSkeleton()
{
    hkaAnimatedSkeleton* local_hkaAnimatedSkeleton = (hkaAnimatedSkeleton*)malloc_(sizeof(hkaAnimatedSkeleton));
    hkaDefaultAnimationControl** local_hkaAnimatedSkeleton_animCtrl_list = (hkaDefaultAnimationControl**)malloc_(sizeof(hkaDefaultAnimationControl*) * 32);
    for (int i = 0; i < 32; i++)
    {
        local_hkaAnimatedSkeleton_animCtrl_list[i] = init_hkaDefaultAnimationControl();
    }
    local_hkaAnimatedSkeleton->animCtrl_list = local_hkaAnimatedSkeleton_animCtrl_list;

    return local_hkaAnimatedSkeleton;
}

void free_hkaAnimatedSkeleton(hkaAnimatedSkeleton* to)
{
    for (int i = 0; i < 32; i++)
    {
        free_hkaDefaultAnimationControl(to->animCtrl_list[i]);
    }
    free(to->animCtrl_list);

    free(to);
}

void copy_hkaDefaultAnimationControl(hkaDefaultAnimationControl* to, const hkaDefaultAnimationControl* from)
{
    copy_hkaAnimationControl(&to->HkaAnimationControl, &from->HkaAnimationControl);
    memcpy(&to->weight, &from->weight, 0x50);
}

hkaDefaultAnimationControl* init_hkaDefaultAnimationControl()
{
    hkaDefaultAnimationControl* local_hkaDefaultAnimationControl = (hkaDefaultAnimationControl*)malloc_(sizeof(hkaDefaultAnimationControl));

    hkaAnimationControl* local_hkaAnimationControl = init_hkaAnimationControl();
    local_hkaDefaultAnimationControl->HkaAnimationControl = *local_hkaAnimationControl;
    free(local_hkaAnimationControl);

    return local_hkaDefaultAnimationControl;
}

void free_hkaDefaultAnimationControl(hkaDefaultAnimationControl* to)
{
    free_hkaAnimationControl(&to->HkaAnimationControl, false);

    free(to);
}

void copy_hkaAnimationControl(hkaAnimationControl* to, const hkaAnimationControl* from)
{
    to->unk_8 = from->unk_8;
    to->unk_c = from->unk_c;
    to->curTimeInAnimation = from->curTimeInAnimation;
    to->weight = from->weight;

    if (from->field0x18_cap > 64)
    {
        FATALERROR("Got %d number of hkaAnimationControl->field0x18_len entries. Only support 64.", from->field0x18_cap);
    }
    to->field0x18_len = from->field0x18_len;
    to->field0x18_cap = from->field0x18_cap;
    memcpy(to->field0x18, from->field0x18, to->field0x18_len);

    if (from->field0x28_cap > 64)
    {
        FATALERROR("Got %d number of hkaAnimationControl->field0x28_len entries. Only support 64.", from->field0x28_cap);
    }
    to->field0x28_len = from->field0x28_len;
    to->field0x28_cap = from->field0x28_cap;
    memcpy(to->field0x28, from->field0x28, to->field0x28_len);

    to->HkaAnimationBinding = from->HkaAnimationBinding;

    to->unk_48 = from->unk_48;
    to->unk_4c = from->unk_4c;
    to->unk_50 = from->unk_50;
}

hkaAnimationControl* init_hkaAnimationControl()
{
    hkaAnimationControl* local_hkaAnimationControl = (hkaAnimationControl*)malloc_(sizeof(hkaAnimationControl));

    local_hkaAnimationControl->field0x18 = (uint8_t*)malloc_(sizeof(uint8_t) * 64);
    local_hkaAnimationControl->field0x28 = (uint8_t*)malloc_(sizeof(uint8_t) * 64);

    return local_hkaAnimationControl;
}

void free_hkaAnimationControl(hkaAnimationControl* to, bool freeself)
{
    free(to->field0x18);
    free(to->field0x28);

    if (freeself)
    {
        free(to);
    }
}


void copy_ChrCtrl_AnimationQueue_field0x10(ChrCtrl_AnimationQueue_field0x10* to, const ChrCtrl_AnimationQueue_field0x10* from)
{
    if (from->array1_len != 4)
    {
        FATALERROR("Got %d number of ChrCtrl_AnimationQueue_field0x10->array1 entries. Only support 4.", from->array1_len);
    }
    if (from->array2_len != 8)
    {
        FATALERROR("Got %d number of ChrCtrl_AnimationQueue_field0x10->array2 entries. Only support 8.", from->array2_len);
    }
    to->array1_len = from->array1_len;
    to->array2_len = from->array2_len;
    memcpy(to->arry2, from->arry2, sizeof(ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem) * to->array2_len);

    //adjust the pointers, since they always point to elems in array2
    for (size_t i = 0; i < to->array1_len; i++)
    {
        if (from->arry1[i] == NULL)
        {
            to->arry1[i] = NULL;
        }
        else
        {
            uint64_t offset = (uint64_t)(from->arry1[i]) - (uint64_t)(from->arry2);
            if (offset > sizeof(ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem*) * to->array2_len)
            {
                FATALERROR("Got invalid offset for ChrCtrl_AnimationQueue_field0x10->array1 entry. Got %x", offset);
            }
            to->arry1[i] = (ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem*)(offset + (uint64_t)(to->arry2)); //preserve the offset, just change base
        }
    }
}

ChrCtrl_AnimationQueue_field0x10* init_ChrCtrl_AnimationQueue_field0x10()
{
    ChrCtrl_AnimationQueue_field0x10* local_ChrCtrl_AnimationQueue_field0x10 = (ChrCtrl_AnimationQueue_field0x10*)malloc_(sizeof(ChrCtrl_AnimationQueue_field0x10));

    local_ChrCtrl_AnimationQueue_field0x10->arry1 = (ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem**)malloc_(sizeof(ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem*) * 4); //allow storage of 4
    local_ChrCtrl_AnimationQueue_field0x10->arry2 = (ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem*)malloc_(sizeof(ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem) * 8); //allow storage of 8

    return local_ChrCtrl_AnimationQueue_field0x10;
}

void free_ChrCtrl_AnimationQueue_field0x10(ChrCtrl_AnimationQueue_field0x10* to)
{
    free(to->arry1);
    free(to->arry2);

    free(to);
}


void copy_ChrCtrl_AnimationQueueEntry(ChrCtrl_AnimationQueueEntry* to, const ChrCtrl_AnimationQueueEntry* from, StateTarget target)
{
    memcpy(&to->unk_0, &from->unk_0, 8);
    copy_hkaDefaultAnimationControl(to->defaultAnimationControl, from->defaultAnimationControl);
    to->HvkAnim_AnimInfoArrayElem = from->HvkAnim_AnimInfoArrayElem;
    memcpy(&to->unk_28, &from->unk_28, 0x50);
}

ChrCtrl_AnimationQueueEntry* init_ChrCtrl_AnimationQueueEntry()
{
    ChrCtrl_AnimationQueueEntry* local_AnimationQueueEntry = (ChrCtrl_AnimationQueueEntry*)malloc_(sizeof(ChrCtrl_AnimationQueueEntry));

    local_AnimationQueueEntry->defaultAnimationControl = init_hkaDefaultAnimationControl();

    return local_AnimationQueueEntry;
}

void free_ChrCtrl_AnimationQueueEntry(ChrCtrl_AnimationQueueEntry* to, bool freeself)
{
    free_hkaDefaultAnimationControl(to->defaultAnimationControl);

    if (freeself)
    {
        free(to);
    }
}


void copy_AnimationQueue(AnimationQueue* to, const AnimationQueue* from)
{
    for (int i = 0; i < 6; i++)
    {
        copy_AnimationQueue_Entry(to->AnimationQueue_Entries[i], from->AnimationQueue_Entries[i]);
    }
}

AnimationQueue* init_AnimationQueue()
{
    AnimationQueue* local_AnimationQueue = (AnimationQueue*)malloc_(sizeof(AnimationQueue));

    for (int i = 0; i < 6; i++)
    {
        local_AnimationQueue->AnimationQueue_Entries[i] = init_AnimationQueue_Entry();
    }

    return local_AnimationQueue;
}

void free_AnimationQueue(AnimationQueue* to)
{
    for (int i = 0; i < 6; i++)
    {
        free_AnimationQueue_Entry(to->AnimationQueue_Entries[i]);
    }

    free(to);
}


void copy_AnimationQueue_Entry(AnimationQueue_Entry* to, const AnimationQueue_Entry* from)
{
    memcpy(&to->unk_0, &from->unk_0, 8);
    memcpy(to->field0x10, from->field0x10, sizeof(to->field0x10));
    copy_AnimationQueue_Entry_sub1(&to->sub1, &from->sub1);
    memcpy(&to->unk_140, &from->unk_140, 8);

    size_t i = 0;
    size_t from_len = ((uint64_t)from->chained_animations_array_end - (uint64_t)from->chained_animations_array_start) / 8;
    size_t to_cap = ((uint64_t)from->chained_animations_array_capEnd - (uint64_t)from->chained_animations_array_start) / 8;
    if (from_len > to_cap)
    {
        FATALERROR("AnimationQueue_Entry->chained_animations_array has a length of %d, but we can only output %d", from_len, to_cap);
    }
    for (i = 0; i < from_len; i++)
    {
        to->chained_animations_array_start[i] = from->chained_animations_array_start[i];
    }
    to->chained_animations_array_end = &to->chained_animations_array_start[i];

    memcpy(&to->unk_168, &from->unk_168, 0x18);
}

AnimationQueue_Entry* init_AnimationQueue_Entry()
{
    AnimationQueue_Entry* local_AnimationQueue_Entry = (AnimationQueue_Entry*)malloc_(sizeof(AnimationQueue_Entry));

    AnimationQueue_Entry_sub1* local_AnimationQueue_Entry_sub1 = init_AnimationQueue_Entry_sub1();
    local_AnimationQueue_Entry->sub1 = *local_AnimationQueue_Entry_sub1;
    free(local_AnimationQueue_Entry_sub1);

    local_AnimationQueue_Entry->chained_animations_array_start = (uint64_t*)malloc_(sizeof(uint64_t) * 16);
    local_AnimationQueue_Entry->chained_animations_array_capEnd = &local_AnimationQueue_Entry->chained_animations_array_start[16];

    return local_AnimationQueue_Entry;
}

void free_AnimationQueue_Entry(AnimationQueue_Entry* to)
{
    free_AnimationQueue_Entry_sub1(&to->sub1, false);
    free(to->chained_animations_array_start);

    free(to);
}


void copy_AnimationQueue_Entry_sub1(AnimationQueue_Entry_sub1* to, const AnimationQueue_Entry_sub1* from)
{
    to->field0x10_cap = from->field0x10_cap;
    to->unk = from->unk;
    to->field0x10_len = from->field0x10_len;
    if (to->field0x10_cap > 8)
    {
        FATALERROR("AnimationQueue_Entry->field0x10_cap is %d, max supported is 8 entries", to->field0x10_cap);
    }

    if (to->field0x10_cap > 0 && to->field0x10 == NULL)
    {
        //need to manually alloc the array for the game
        to->field0x10 = (AnimationQueue_Entry_sub1_field0x10**)(*(falloc*)*(uint64_t*)(*((uint64_t*)to->padding_1[0]) + 0x50))(to->padding_1[0], (to->field0x10_cap) * 8, 8);
        memset(to->field0x10, 0, to->field0x10_cap * 8);
    }

    //this array is allocated and not pre-populated with pointers in it's entries
    for (size_t i = 0; i < to->field0x10_len; i++)
    {
        if (from->field0x10[i] == NULL)
        {
            FATALERROR("Why is AnimationQueue_Entry->field0x10[%d] null?", i);
        }
        if (to->field0x10[i] == NULL)
        {
            //need to manually alloc the entry for the game
            to->field0x10[i] = (AnimationQueue_Entry_sub1_field0x10*)(*(falloc*)*(uint64_t*)(*((uint64_t*)to->padding_1[0]) + 0x50))(to->padding_1[0], 2 * 8, 8);
        }
        copy_AnimationQueue_Entry_sub1_field0x10(to->field0x10[i], from->field0x10[i]);
    }
}

AnimationQueue_Entry_sub1* init_AnimationQueue_Entry_sub1()
{
    AnimationQueue_Entry_sub1* local_AnimationQueue_Entry_sub1 = (AnimationQueue_Entry_sub1*)malloc_(sizeof(AnimationQueue_Entry_sub1));

    local_AnimationQueue_Entry_sub1->field0x10 = (AnimationQueue_Entry_sub1_field0x10**)malloc_(sizeof(AnimationQueue_Entry_sub1_field0x10*) * 8);
    for (size_t i = 0; i < 8; i++)
    {
        local_AnimationQueue_Entry_sub1->field0x10[i] = (AnimationQueue_Entry_sub1_field0x10*)malloc_(sizeof(AnimationQueue_Entry_sub1_field0x10));
    }

    return local_AnimationQueue_Entry_sub1;
}

void free_AnimationQueue_Entry_sub1(AnimationQueue_Entry_sub1* to, bool freeself)
{
    for (size_t i = 0; i < 8; i++)
    {
        free(to->field0x10[i]);
    }
    free(to->field0x10);

    if (freeself)
    {
        free(to);
    }
}


void copy_AnimationQueue_Entry_sub1_field0x10(AnimationQueue_Entry_sub1_field0x10* to, const AnimationQueue_Entry_sub1_field0x10* from)
{
    to->parent_AnimationQueue_Entry_field0x10 = from->parent_AnimationQueue_Entry_field0x10;
    to->unk_8 = from->unk_8;
}

// ---- forward declarations (tree has no cycles; fwd-decl avoids ordering) -----
static void serialize_ChrAsm(StateVisitor&, const ChrAsm*);
static void serialize_ChrAsmModel(StateVisitor&, const ChrAsmModel*);
static void serialize_ProEquipCtrl(StateVisitor&, const ProEquipCtrl*);
static void serialize_WeaponEquipCtrl(StateVisitor&, const WeaponEquipCtrl*);
static void serialize_RingEquipCtrl(StateVisitor&, const RingEquipCtrl*);
static void serialize_PlayerGameData(StateVisitor&, const PlayerGameData*);
static void serialize_EquipGameData(StateVisitor&, const EquipGameData*);
static void serialize_EquipItemData(StateVisitor&, const EquipItemData*);
static void serialize_EquipMagicData(StateVisitor&, const EquipMagicData*);
static void serialize_ChrIns(StateVisitor&, const ChrIns*);
static void serialize_ChrAttachSys(StateVisitor&, const ChrAttachSys*);
static void serialize_ChrIns_field0x2c8(StateVisitor&, const ChrIns_field0x2c8*);
static void serialize_EntityThrowAnimationStatus(StateVisitor&, const EntityThrowAnimationStatus*);
static void serialize_ThrowSelfEsc(StateVisitor&, const ThrowSelfEsc*);
static void serialize_AttackInfo(StateVisitor&, const AttackInfo*);
static void serialize_QwcSpEffectEquipCtrl(StateVisitor&, const QwcSpEffectEquipCtrl*);
static void serialize_SpecialEffect(StateVisitor&, const SpecialEffect*);
static void serialize_SpecialEffect_Info(StateVisitor&, const SpecialEffect_Info*);
static void serialize_PlayerCtrl(StateVisitor&, const PlayerCtrl*);
static void serialize_ArrowTurnAnim(StateVisitor&, const ArrowTurnAnim*);
static void serialize_SpinJoint(StateVisitor&, const SpinJoint*);
static void serialize_TurnAnim(StateVisitor&, const TurnAnim*);
static void serialize_ChrCtrl(StateVisitor&, const ChrCtrl*);
static void serialize_WalkAnim_Twist(StateVisitor&, const WalkAnim_Twist*);
static void serialize_WalkAnim_Twist_Field0x228Elem(StateVisitor&, const WalkAnim_Twist_Field0x228Elem*);
static void serialize_WalkAnim_Twist_Field0x228Elem_field0x10elem(StateVisitor&, const WalkAnim_Twist_Field0x228Elem_field0x10elem*);
static void serialize_ActionCtrl(StateVisitor&, const ActionCtrl*);
static void serialize_ActionCtrl_0x30Substruct(StateVisitor&, const ActionCtrl_0x30Substruct*);
static void serialize_EzState_detail_EzStateMachineImpl(StateVisitor&, const EzState_detail_EzStateMachineImpl*);
static void serialize_EzStateRegisterSet(StateVisitor&, const EzStateRegisterSet*);
static void serialize_HavokChara(StateVisitor&, const HavokChara*);
static void serialize_FrpgRagdollIns(StateVisitor&, const FrpgRagdollIns*);
static void serialize_hkpCharacterProxy(StateVisitor&, const hkpCharacterProxy*);
static void serialize_map_part_link(StateVisitor&, const char*, HitIns* const*);
static void serialize_AnimationMediator(StateVisitor&, const AnimationMediator*);
static void serialize_AnimationMediatorStateEntry(StateVisitor&, const AnimationMediatorStateEntry*);
static void serialize_ChrCtrl_AnimationQueue(StateVisitor&, const ChrCtrl_AnimationQueue*);
static void serialize_ChrCtrl_AnimationQueue_field0x20(StateVisitor&, const ChrCtrl_AnimationQueue_field0x20*);
static void serialize_hkaAnimatedSkeleton(StateVisitor&, const hkaAnimatedSkeleton*);
static void serialize_hkaDefaultAnimationControl(StateVisitor&, const hkaDefaultAnimationControl*);
static void serialize_hkaAnimationControl(StateVisitor&, const hkaAnimationControl*);
static void serialize_ChrCtrl_AnimationQueue_field0x10(StateVisitor&, const ChrCtrl_AnimationQueue_field0x10*);
static void serialize_ChrCtrl_AnimationQueueEntry(StateVisitor&, const ChrCtrl_AnimationQueueEntry*, const ChrCtrl_AnimationQueue_field0x10*);
static void serialize_AnimationQueue(StateVisitor&, const AnimationQueue*);
static void serialize_AnimationQueue_Entry(StateVisitor&, const AnimationQueue_Entry*);
static void serialize_AnimationQueue_Entry_sub1(StateVisitor&, const AnimationQueue_Entry_sub1*);
static void serialize_AnimationQueue_Entry_sub1_field0x10(StateVisitor&, const AnimationQueue_Entry_sub1_field0x10*);

// ---- leaf / small structs ---------------------------------------------------

static void serialize_ChrAsm(StateVisitor& v, const ChrAsm* a)
{
    v.begin("ChrAsm");
    v.field("equipped_weapon_style", a->equipped_weapon_style);
    v.field("l_hand_equipped_index", a->l_hand_equipped_index);
    v.field("r_hand_equipped_index", a->r_hand_equipped_index);
    v.field("l_arrow_equipped_index", a->l_arrow_equipped_index);
    v.field("r_arrow_equipped_index", a->r_arrow_equipped_index);
    v.field("l_bolt_equipped_index", a->l_bolt_equipped_index);
    v.field("r_bolt_equipped_index", a->r_bolt_equipped_index);
    v.blob("equip_items", a->equip_items, sizeof(a->equip_items));
    v.field("transformProtectorId", a->transformProtectorId);
    v.field("transformProtectorId_HalfCamo", a->transformProtectorId_HalfCamo);
    v.field("unk_7c", a->unk_7c);
    v.end();
}

// The equipment model assembly is this machine's rendering state: which part models it has loaded (filecap_array) and the
// load/assembly state that goes with them, with regions the game never initialises (heap leftovers such as
// "enableDeprecatedWelding" seen in hairColor). Writing another machine's values over it made the model code reference render
// resources this machine never created (stale handle in the render thread's command dispatch, right after the start-state
// handshake). copy_PlayerIns still saves and restores it on each machine; it is neither compared nor sent.
static void serialize_ChrAsmModel(StateVisitor& v, const ChrAsmModel* m)
{
    (void)m;
    v.begin("ChrAsmModel");
    v.excluded("model_assembly", sizeof(ChrAsmModel));
    v.end();
}

static void serialize_ProEquipCtrl(StateVisitor& v, const ProEquipCtrl* p)
{
    v.begin("ProEquipCtrl");
    serialize_SpecialEffect(v, p->spEffectList);
    v.length("array_len", p->array_len);
    for (int i = 0; i < 5; i++) v.field("equipped_armors_ids", p->equipped_armors_ids[i]);
    v.end();
}

static void serialize_WeaponEquipCtrl(StateVisitor& v, const WeaponEquipCtrl* p)
{
    v.begin("WeaponEquipCtrl");
    serialize_SpecialEffect(v, p->spEffectList);
    v.length("array_len", p->array_len);
    for (int i = 0; i < 2; i++) v.field("equipped_weapons_ids", p->equipped_weapons_ids[i]);
    v.end();
}

static void serialize_RingEquipCtrl(StateVisitor& v, const RingEquipCtrl* p)
{
    v.begin("RingEquipCtrl");
    serialize_SpecialEffect(v, p->spEffectList);
    v.length("array_len", p->array_len);
    for (int i = 0; i < 2; i++) v.field("equipped_rings_ids", p->equipped_rings_ids[i]);
    v.end();
}

static void serialize_EquipItemData(StateVisitor& v, const EquipItemData* e)
{
    v.begin("EquipItemData");
    v.blob("quickbar", e->quickbar, sizeof(e->quickbar));
    v.field("selectedQuickbarItem", e->selectedQuickbarItem);
    v.end();
}

static void serialize_EquipMagicData(StateVisitor& v, const EquipMagicData* e)
{
    v.begin("EquipMagicData");
    v.blob("equippedMagicList", e->equippedMagicList, sizeof(e->equippedMagicList));
    v.field("curSelectedMagicSlot", e->curSelectedMagicSlot);
    v.end();
}

// Mirrors copy_EquipInventoryData. The start-state handshake needs it too: the other machine's copy of a character starts
// with an empty list, and UnpackRollbackInput resolves every equipped item id against this list.
static void serialize_EquipInventoryData(StateVisitor& v, const EquipInventoryData* d)
{
    v.begin("EquipInventoryData");
    const uint32_t len = d->itemlist2 != NULL ? d->itemList2_len : 0;
    v.length("itemList2_len", len);
    if (len != 0)
    {
        v.blob("itemlist2", d->itemlist2, sizeof(EquipInventoryDataItem) * len);
    }
    v.field("itemCount", d->itemCount);
    v.field("keyCount", d->keyCount);
    v.field("highestItemIndex", d->highestItemIndex);
    v.field("index_of_last_pickedup_item", d->index_of_last_pickedup_item);
    v.end();
}

static void serialize_EquipGameData(StateVisitor& v, const EquipGameData* e)
{
    v.begin("EquipGameData");
    v.blob("EquipItemToInventoryIndexMap", e->EquipItemToInventoryIndexMap, sizeof(e->EquipItemToInventoryIndexMap));
    v.blob("EquipItemToInventoryIndexMap_index_updated", e->EquipItemToInventoryIndexMap_index_updated, sizeof(e->EquipItemToInventoryIndexMap_index_updated));
    serialize_ChrAsm(v, &e->chrasm);
    serialize_EquipInventoryData(v, &e->equippedInventory);
    serialize_EquipMagicData(v, e->equipMagicData);
    serialize_EquipItemData(v, &e->equippedItemsInQuickbar);
    v.field("amountOfItemUsedFromInventory", e->amountOfItemUsedFromInventory);
    v.field("itemInventoryIdCurrentlyBeingUsedFromInventory", e->itemInventoryIdCurrentlyBeingUsedFromInventory);
    v.end();
}

// copy_PlayerGameData_AttributeInfo / _ChrProperties memcpy the whole struct, so
// these blob it for full, bit-exact coverage (their dedicated prints delegate here).
static void serialize_PlayerGameData_AttributeInfo(StateVisitor& v, const PlayerGameData_AttributeInfo* a)
{
    v.begin("PlayerGameData_AttributeInfo");
    // not rolled back (copy_PlayerGameData), and a player's number differs per instance
    v.excluded("player_number_1indexed", sizeof(a->player_number_1indexed));
    //Hp (+0x4), Mp (+0x10) and Sp (+0x20) are mirrors Compute_PlayerGameData_value_updates re-derives every frame from
    //ChrIns curHp/curMp/curSp (which are compared). The local character's refresh runs at a different point in the frame
    //than the other machine's copy, so the mirror trails by one regen tick on one side. Copied and applied, not compared.
    const uint8_t* attr = (const uint8_t*)a;
    v.excluded("Hp_mirror", 4);
    v.blob("MaxHp_to_BaseMaxMp", attr + 0x8, 0x8);
    v.excluded("Mp_mirror", 4);
    v.blob("MaxMp_to_unk_1c", attr + 0x14, 0xc);
    v.excluded("Sp_mirror", 4);
    v.blob("AttributeInfo", attr + 0x24, 0x10b - 0x24);
    //written by the save routine for the local character only (see copy_PlayerGameData): 0xff after a launch, the Estus count
    //from the first autosave on, which can come mid-session on one machine
    v.excluded("save_replenishable_item_count", 1);
    v.blob("AttributeInfo_after_save_count", attr + 0x10c, sizeof(*a) - 0x10c);
    static_assert(offsetof(PlayerGameData_AttributeInfo, Hp) == 0x4 && offsetof(PlayerGameData_AttributeInfo, Mp) == 0x10
        && offsetof(PlayerGameData_AttributeInfo, Sp) == 0x20 && offsetof(PlayerGameData_AttributeInfo, save_replenishable_item_count) == 0x10b,
        "AttributeInfo mirror offsets");
    v.end();
}

static void serialize_PlayerGameData_ChrProperties(StateVisitor& v, const PlayerGameData_ChrProperties* c)
{
    v.begin("PlayerGameData_ChrProperties");
    v.blob("ChrProperties", c, sizeof(*c));
    v.end();
}

// These are NOT part of the rollback snapshot (copy_PlayerIns skips chrAsmModelRes;
// copy_ChrIns skips field0x18). Provided only so their existing debug print_X can
// delegate to a serializer; not called from serialize_PlayerIns.
static void serialize_ChrAsmModelRes_Elem(StateVisitor& v, const ChrAsmModelRes_Elem* e)
{
    v.begin("ChrAsmModelRes_Elem");
    v.field("curModelId", e->curModelId);
    v.field("newModelId", e->newModelId);
    v.end();
}

static void serialize_ChrAsmModelRes(StateVisitor& v, const ChrAsmModelRes* m)
{
    v.begin("ChrAsmModelRes");
    v.field("magic_state", m->magic_state);
    for (int i = 0; i < 14; i++) serialize_ChrAsmModelRes_Elem(v, &m->arry[i]);
    v.end();
}

static void serialize_ChrIns_field0x18(StateVisitor& v, const ChrIns_field0x18* f)
{
    v.begin("ChrIns_field0x18");
    v.field("throw_animId", f->throw_animId);
    v.field("animId", f->animId);
    v.field("IsEnableAnimLoop", f->IsEnableAnimLoop);
    v.end();
}

static void serialize_PlayerGameData(StateVisitor& v, const PlayerGameData* p)
{
    v.begin("PlayerGameData");
    serialize_PlayerGameData_AttributeInfo(v, &p->attribs);
    serialize_EquipGameData(v, &p->equipGameData);
    serialize_PlayerGameData_ChrProperties(v, &p->ChrProperties);
    v.end();
}

static void serialize_AttackInfo(StateVisitor& v, const AttackInfo* a)
{
    v.begin("AttackInfo");
    v.blob("data_0", a->data_0, sizeof(a->data_0));
    v.ptr_flag("attacker", (void*)a->attacker);   // ChrIns ptrs
    v.ptr_flag("defender", (void*)a->defender);
    serialize_handle(v, "attacker_handle", a->attacker_handle);
    //The record is filled from a stack struct that leaves some bytes unset, so they hold whatever the stack had: a return
    //address (0x140388769) at 0x148, and the low half of a heap address (different on each machine) at 0x188 and 0x198.
    //Ghidra has no access to any of them (AttackInfo: 0x140, then 0x150; 0x184, then 0x18c; 0x194, then 0x1a0).
    v.blob_holes("data_1", a->data_1, sizeof(a->data_1), { { 0x148 - 0x144, 8, StateVisitor::Hole::Pad },
        { 0x188 - 0x144, 4, StateVisitor::Hole::Pad }, { 0x198 - 0x144, 8, StateVisitor::Hole::Pad } });
    v.end();
}

static void serialize_ThrowSelfEsc(StateVisitor& v, const ThrowSelfEsc* t)
{
    v.begin("ThrowSelfEsc");
    v.blob("m_cycleTime", &t->m_cycleTime, 0x18);   // copy memcpy's 0x18 from m_cycleTime
    v.end();
}

static void serialize_EntityThrowAnimationStatus(StateVisitor& v, const EntityThrowAnimationStatus* e)
{
    v.begin("EntityThrowAnimationStatus");
    v.ptr_flag("playerins_parent", (void*)e->playerins_parent);   // heap parent ptr
    v.ptr_flag("throw_paramdef", (void*)e->throw_paramdef);       // loaded-param ptr
    v.blob("unk_18", &e->unk_18, offsetof(EntityThrowAnimationStatus, ThrowPairHandle) - offsetof(EntityThrowAnimationStatus, unk_18));
    //a player's handle, which is different on each machine for the same character
    serialize_handle(v, "ThrowPairHandle", e->ThrowPairHandle);
    v.blob("unk_28", &e->unk_28, offsetof(EntityThrowAnimationStatus, throwSelfEsc) - offsetof(EntityThrowAnimationStatus, unk_28));
    if (e->throwSelfEsc)
    {
        v.field("throwSelfEsc_present", true);
        serialize_ThrowSelfEsc(v, e->throwSelfEsc);
    }
    else
    {
        v.field("throwSelfEsc_present", false);
    }
    v.blob_holes("unk_60", &e->unk_60, 0x50, { { 0xc, 4, StateVisitor::Hole::Pad }, { 0x41, 3, StateVisitor::Hole::Pad }, { 0x49, 3, StateVisitor::Hole::Pad } });
    v.end();
}

static void serialize_QwcSpEffectEquipCtrl(StateVisitor& v, const QwcSpEffectEquipCtrl* q)
{
    v.begin("QwcSpEffectEquipCtrl");
    v.count("arry", q->arry_len);
    for (size_t i = 0; i < q->arry_len; i++) v.field("arry", q->arry[i]);
    v.field("unk_24", q->unk_24);
    v.field("unk_28", q->unk_28);
    v.field("unk_2c", q->unk_2c);
    v.end();
}

//NS_FRPG::SpEffectParam::Build_ParamInfo @140532410: fills a node's param_info (row id + SpEffectParam row pointer) from a row id
typedef void (*SpEffectParam_Build_ParamInfo_t)(void* param_info, int32_t row_id);
static const uint64_t SpEffectParam_Build_ParamInfo_offset = 0x532410;

static void serialize_SpecialEffect_Info(StateVisitor& v, const SpecialEffect_Info* s)
{
    // linked list; walk via ->next (capped) mirroring copy_SpecialEffect_Info
    v.begin("SpecialEffect_Info");
    size_t n = 0;
    for (const SpecialEffect_Info* c = s; c != NULL && n < max_preallocated_SpecialEffect_Info; c = c->next)
    {
        n++;
    }
    // The count goes first so the start-state handshake can give the receiver's saved list the sender's length:
    // a saved list is one contiguous block of max_preallocated_SpecialEffect_Info nodes (copy_SpecialEffect_Info),
    // and loading it grows or shrinks the game's list to match.
    const bool rebuild = v.mode == StateVisitor::Mode::Apply;
    if (rebuild)
    {
        size_t theirs = 0;
        if (s != NULL && v.apply_count("nodes", &theirs))
        {
            if (theirs == 0 || theirs > max_preallocated_SpecialEffect_Info)
            {
                v.apply_problem("nodes", "sender has " + std::to_string(theirs) + " nodes");
                theirs = theirs == 0 ? 1 : max_preallocated_SpecialEffect_Info;
            }
            SpecialEffect_Info* nodes = (SpecialEffect_Info*)s;
            for (size_t i = 0; i < theirs; i++)
            {
                nodes[i].next = (i + 1 < theirs) ? &nodes[i + 1] : NULL;
                nodes[i].prev = (i > 0) ? &nodes[i - 1] : NULL;
            }
            n = theirs;
        }
    }
    else
    {
        v.count("nodes", n);
    }
    n = 0;
    const SpecialEffect_Info* cur = s;
    while (cur && n < max_preallocated_SpecialEffect_Info)
    {
        // Padding (Ghidra, 2026-09-25): +0x2b..+0x2f, which Construct_SpecialEffect_Info, Init_via_Copy_SpecialEffect_Info and
        // Step_SpecialEffect_Info never write, and param_info+0x4, the gap before its pointer that SpEffectParam::Build_ParamInfo
        // (140532410) never writes. A live node carries heap leftovers there ("_End" seen)
        // +0x20 target and +0x24 attacker are character handles, which are machine-relative (PlayerHandles.h). Copying the
        // sender's into this machine's node named the wrong character and crashed the effect's rendering.
        v.blob("data_0", cur->data_0, 0x20);
        serialize_handle(v, "target", cur->data_0_struct.target);
        serialize_handle(v, "attacker", cur->data_0_struct.attacker);
        v.blob("data_0_28", cur->data_0 + 0x28, 3);
        v.padding("data_0_pad_2b", cur->data_0 + 0x2b, 5);
        v.blob("param_info_rowId", cur->data_0 + 0x30, 4);
        v.padding("param_info_pad_4", cur->data_0 + 0x34, 4);
        if (rebuild && v.applying())
        {
            // the row pointer belongs to this process: look the (just applied) row id up again
            int32_t row_id;
            memcpy(&row_id, cur->data_0 + 0x30, 4);
            ((SpEffectParam_Build_ParamInfo_t)(Game::ds1_base + SpEffectParam_Build_ParamInfo_offset))((void*)(cur->data_0 + 0x30), row_id);
        }
        v.ptr_flag("paramRowBytes", (void*)cur->paramRowBytes);   // loaded-param ptr
        cur = cur->next;
        n++;
    }
    v.end();
}

static void serialize_SpecialEffect(StateVisitor& v, const SpecialEffect* s)
{
    v.begin("SpecialEffect");
    serialize_SpecialEffect_Info(v, s->specialEffect_Info);
    v.field("speffectIsBeingRun", s->speffectIsBeingRun);
    v.blob("unk_11", s->unk_11, sizeof(s->unk_11));
    v.field("unk_14", s->unk_14);
    v.field("flags", s->flags);
    v.field("unk_24", s->unk_24);
    v.field("debugActivateSpEffect", s->debugActivateSpEffect);
    v.field("unk_34", s->unk_34);
    v.end();
}

static void serialize_ChrAttachSys(StateVisitor& v, const ChrAttachSys* c)
{
    // Still shallow: which slot types are in the chain, not their contents. Sorted, because the game rotates the chain
    // every frame, and cosmetic slots left out (attach_slot_is_cosmetic).
    v.begin("ChrAttachSys");
    uint32_t types[64];
    size_t count = 0;
    size_t cosmetic = 0;
    size_t walked = 0;
    for (const AttachSysSlotBaseImpl* s = c->SysSlots; s != NULL && walked < 256; s = s->next, walked++)
    {
        if (attach_slot_is_cosmetic(s->slotType))
        {
            cosmetic++;
        }
        else if (attach_slot_is_owner_only(s->slotType))
        {
            // left out of the dump too: the owner always has them and the other machine never does
        }
        else if (count < sizeof(types) / sizeof(types[0]))
        {
            types[count++] = s->slotType;
        }
    }
    for (size_t i = 1; i < count; i++)
    {
        for (size_t j = i; j > 0 && types[j - 1] > types[j]; j--)
        {
            uint32_t t = types[j];
            types[j] = types[j - 1];
            types[j - 1] = t;
        }
    }
    v.count("slots", count);
    for (size_t i = 0; i < count; i++)
    {
        v.field("slotType", types[i]);
    }
    v.note("cosmetic_slots_not_compared", std::to_string(cosmetic));
    v.end();
}

static void serialize_ChrIns_field0x2c8(StateVisitor& v, const ChrIns_field0x2c8* f)
{
    v.begin("ChrIns_field0x2c8");
    //+0x18 is the character's own handle (FUN_14033d1b0 -> FUN_1405e61e0 writes it every frame), which is machine-relative
    v.blob("unk_8", &f->unk_8, 0x10);
    serialize_handle(v, "handle", f->unk_18);
    v.padding("unk_1c", f->unk_1c, sizeof(f->unk_1c));
    v.field("unk_28", f->unk_28);
    v.field("unk_2c", f->unk_2c);
    v.blob_holes("unk_38", &f->unk_38, 0x10, { { 0x4, 4, StateVisitor::Hole::Pad } });
    v.field("unk_50", f->unk_50);
    v.end();
}

// Which map part a character is linked to, as (block number, index in the block's part array): the same on every machine
// that has the same map loaded. The part's contents are world state and are not serialized. APPLY (the start-state
// handshake) links this machine's part of the same block and index.
static void serialize_map_part_link(StateVisitor& v, const char* name, HitIns* const* link)
{
    //-1/-1: no link. -2/-2: linked to something that is not a map part (the collision of a map object), which has no
    //name both machines share: only that it is one is compared, and APPLY leaves this machine's link alone.
    int32_t block = -1, index = -1;
    if (!map_part_locate(*link, &block, &index))
    {
        block = -2;
        index = -2;
    }
    v.begin(name);
    v.field("block", block);
    v.field("index", index);
    v.end();
    if (v.applying() && index != -2)
    {
        HitIns* part = index < 0 ? NULL : map_part_resolve(block, index);
        if (index >= 0 && part == NULL)
        {
            FATALERROR("serialize_map_part_link: %s is part %d of block %d on the sender, which this machine has not loaded", name, index, block);
        }
        *(HitIns**)link = part;
    }
}

static void serialize_SpinJoint(StateVisitor& v, const SpinJoint* s)
{
    v.begin("SpinJoint");
    // +0x8: padding. Init_NS_FRPG::SpinJoint (140442440) writes +0x0 and +0x10 on, never +0x8, so it keeps whatever the
    // allocator left there (seen null, a stale heap address, and a pointer into a live but unrelated object)
    v.padding("unk_8", &s->unk_8, sizeof(s->unk_8));
    v.blob("spin_bone_index", &s->spin_bone_index, 96);
    v.blob_holes("disableUpdate", &s->disableUpdate, 8, { { 0x1, 7, StateVisitor::Hole::Pad } });
    v.end();
}

static void serialize_TurnAnim(StateVisitor& v, const TurnAnim* t)
{
    v.begin("TurnAnim");
    v.padding("unk_8", &t->unk_8, sizeof(t->unk_8));   // as SpinJoint: Init_NS_FRPG::TurnAnim (14039ee90) never writes it
    v.blob("turnL", &t->turnL, 0x28);
    serialize_SpinJoint(v, t->joint_UpperRoot);
    serialize_SpinJoint(v, t->joint_LowerRoot);
    serialize_SpinJoint(v, t->joint_spine1_1);
    serialize_SpinJoint(v, t->joint_spine_1);
    serialize_SpinJoint(v, t->joint_master);
    v.blob("unk_70", &t->unk_70, 0x120);
    v.field("unk_198", t->unk_198);
    v.end();
}

static void serialize_ArrowTurnAnim(StateVisitor& v, const ArrowTurnAnim* a)
{
    v.begin("ArrowTurnAnim");
    serialize_TurnAnim(v, &a->turnAnim);
    serialize_SpinJoint(v, a->joint_spine_2);
    serialize_SpinJoint(v, a->joint_spine1_2);
    v.blob_holes("unk_1b8", &a->unk_1b8, 8, { { 0x4, 4, StateVisitor::Hole::Pad } });
    v.end();
}

static void serialize_hkpCharacterProxy(StateVisitor& v, const hkpCharacterProxy* h)
{
    v.begin("hkpCharacterProxy");
    v.field("unk_8", h->unk_8);
    v.field("unk_c", h->unk_c);
    //The contact set the proxy integrates against. Hash the geometry and the shape keys; the two
    //hkpCdBody pointers are live game addresses, so only their null/non-null-ness is comparable.
    v.count("m_manifold", (size_t)(h->m_manifold_len > 0 ? h->m_manifold_len : 0));
    for (int32_t i = 0; i < h->m_manifold_len && h->m_manifold != NULL; i++)
    {
        const hkpRootCdPoint* p = &h->m_manifold[i];
        v.begin("contact");
        v.blob("m_position", p->m_position, sizeof(p->m_position));
        v.blob("m_separatingNormal", p->m_separatingNormal, sizeof(p->m_separatingNormal));
        v.field("m_distance", p->m_distance);
        v.ptr_flag("m_rootCollidableA", p->m_rootCollidableA);
        v.field("m_shapeKeyA", p->m_shapeKeyA);
        v.padding("m_shapeKeyA_pad", &p->m_shapeKeyA_pad, sizeof(p->m_shapeKeyA_pad));
        v.ptr_flag("m_rootCollidableB", p->m_rootCollidableB);
        v.field("m_shapeKeyB", p->m_shapeKeyB);
        v.padding("m_shapeKeyB_pad", &p->m_shapeKeyB_pad, sizeof(p->m_shapeKeyB_pad));
        v.end();
    }
    v.blob("m_velocity", &h->m_velocity, 0x20);
    v.ptr_flag("HkpSimpleShapePhantom", h->HkpSimpleShapePhantom);   // heap phantom ptr
    v.blob("m_dynamicFriction", &h->m_dynamicFriction, 0x40);
    v.blob("m_maxSlopeCosine", &h->m_maxSlopeCosine, 24);
    v.end();
}

static void serialize_HavokChara(StateVisitor& v, const HavokChara* h)
{
    v.begin("HavokChara");
    v.blob("RotAngleUnkWep", &h->RotAngleUnkWep, 0x38);
    serialize_hkpCharacterProxy(v, h->char_proxy);
    v.blob_holes("unk_60", &h->unk_60, 0x98, { { 0xe, 2, StateVisitor::Hole::Pad }, { 0x8d, 1, StateVisitor::Hole::Pad }, { 0x94, 4, StateVisitor::Hole::Pad } });
    v.blob_holes("unk_100", &h->unk_100, 0xe8, { { 0x4, 12, StateVisitor::Hole::Pad } });
    serialize_map_part_link(v, "cast_part", &h->hitIns);
    v.blob_holes("unk_1f0", &h->unk_1f0, 0x58, { { 0x5, 1, StateVisitor::Hole::Pad }, { 0xb, 5, StateVisitor::Hole::Pad }, { 0x52, 6, StateVisitor::Hole::Pad } });
    v.blob_holes("unk_258", &h->unk_258, 0x38, { { 0x2d, 3, StateVisitor::Hole::Pad } });
    serialize_SavedHavokPhantom(v, "phantom1", &h->saved_phantom_1);
    serialize_SavedHavokPhantom(v, "phantom2", &h->saved_phantom_2);
    serialize_SavedHavokPhantom(v, "proxy_phantom", &h->saved_proxy_phantom);
    v.end();
}

//The ragdoll's own update state and its bodies. The bodies are the hurtboxes a damage cast hits, and `mode`, the update accumulator
//and the blend timers decide whether a frame moves them at all, so all of it is compared.
static void serialize_FrpgRagdollIns(StateVisitor& v, const FrpgRagdollIns* r)
{
    v.begin("FrpgRagdollIns");
    v.field("type", r->base.type);
    v.field("unk_68", r->unk_68);
    v.field("unk_6c", r->unk_6c);
    v.field("unk_70", r->unk_70);
    v.field("mode", r->mode);
    v.field("target_mode", r->target_mode);
    v.field("unk_88", r->unk_88);
    v.field("update_interval", r->update_interval);
    v.field("update_accumulator", r->update_accumulator);
    v.field("unk_94", r->unk_94);
    v.blob("unk_98", r->unk_98, sizeof(r->unk_98));
    v.blob("unk_a0", r->unk_a0, sizeof(r->unk_a0));
    v.field("blend_time_left", r->blend_time_left);
    v.field("unk_b4", r->unk_b4);
    v.field("unk_b8", r->unk_b8);
    v.field("unk_bc", r->unk_bc);
    v.field("unk_c0", r->unk_c0);
    v.field("unk_c4", r->unk_c4);
    v.field("unk_d8", r->unk_d8);
    v.field("unk_dc", r->unk_dc);
    for (int i = 0; i < 4; i++) v.field("target_position", r->target_position[i]);
    v.blob("unk_120", r->unk_120, sizeof(r->unk_120));
    v.blob("unk_130", r->unk_130, sizeof(r->unk_130));
    v.field("unk_180", r->unk_180);
    v.field("unk_184", r->unk_184);
    v.blob("body_flags", r->body_flags, r->saved_body_count);
    v.blob("bone_flags", r->bone_flags, r->saved_bone_count);

    v.begin("pose");
    v.count("local_transforms", r->pose->field0x8_len);
    v.blob("local_transforms", r->pose->field0x8, (size_t)r->pose->field0x8_len * 0x30);
    v.count("model_transforms", r->pose->field0x18_len);
    v.blob("model_transforms", r->pose->field0x18, (size_t)r->pose->field0x18_len * 0x30);
    v.blob("pose_bone_flags", r->pose->field0x28, (size_t)r->pose->field0x28_len * sizeof(uint32_t));
    v.field("unk_38", r->pose->unk_38);
    v.field("unk_48", r->pose->unk_48);
    v.field("unk_4c", r->pose->unk_4c);
    v.end();

    v.count("bodies", r->saved_body_count);
    for (uint32_t i = 0; i < r->saved_body_count; i++)
    {
        serialize_hkpMotion(v, &r->saved_body_motions[i]);
    }
    v.end();
}


// ---- EzState / ActionCtrl ---------------------------------------------------

static void serialize_EzStateRegisterSet(StateVisitor& v, const EzStateRegisterSet* e)
{
    v.begin("EzStateRegisterSet");
    for (size_t i = 0; i < 8; i++)
    {
        v.blob("register", e->arry[i].data_0, sizeof(EzStateRegister));
    }
    v.end();
}

static void serialize_EzState_detail_EzStateMachineImpl(StateVisitor& v, const EzState_detail_EzStateMachineImpl* e)
{
    v.begin("EzStateMachineImpl");
    // data_0+8 is the current state, a pointer into the loaded ESD file (per-process address). TODO: hash it relative to the
    // ESD's base; for now null/non-null, and the state ids in ActionCtrl cover which state it is
    v.blob_holes("data_0", e->data_0, sizeof(e->data_0), { { 8, 8, StateVisitor::Hole::Ptr } });
    serialize_EzStateRegisterSet(v, &e->EzStateRegisterSet1);
    serialize_EzStateRegisterSet(v, &e->EzStateRegisterSet2);
    v.blob("data_1", e->data_1, sizeof(e->data_1));
    v.blob("data_2", e->data_2, sizeof(e->data_2));
    v.end();
}

static void serialize_ActionCtrl_0x30Substruct(StateVisitor& v, const ActionCtrl_0x30Substruct* a)
{
    v.begin("ActionCtrl_0x30Substruct");
    serialize_EzState_detail_EzStateMachineImpl(v, a->EzStateMachineImpl);
    v.blob("actionIsValid", &a->actionIsValid, 0x18);
    v.end();
}

static void serialize_ActionCtrl(StateVisitor& v, const ActionCtrl* a)
{
    v.begin("ActionCtrl");
    v.field("unk_8", a->unk_8);
    serialize_ActionCtrl_0x30Substruct(v, &a->passive_state);
    serialize_ActionCtrl_0x30Substruct(v, &a->active_state);
    v.blob_holes("ezStatePassiveState_region", &a->ezStatePassiveState, offsetof(ActionCtrl, parried_by_handle) - offsetof(ActionCtrl, ezStatePassiveState), { { 0x31, 1, StateVisitor::Hole::Pad }, { 0x33, 1, StateVisitor::Hole::Pad }, { 0x36, 2, StateVisitor::Hole::Pad }, { 0x47, 1, StateVisitor::Hole::Pad }, { 0xb9, 3, StateVisitor::Hole::Pad }, { 0x125, 3, StateVisitor::Hole::Pad }, { 0x12d, 3, StateVisitor::Hole::Pad }, { 0x134, 5, StateVisitor::Hole::Pad }, { 0x13d, 1, StateVisitor::Hole::Pad }, { 0x165, 3, StateVisitor::Hole::Pad }, { 0x169, 3, StateVisitor::Hole::Pad }, { 0x16f, 1, StateVisitor::Hole::Pad }, { 0x171, 3, StateVisitor::Hole::Pad }, { 0x2a6, 2, StateVisitor::Hole::Pad }, { 0x2ad, 3, StateVisitor::Hole::Pad }, { 0x3ed, 3, StateVisitor::Hole::Pad }, { 0x3f5, 3, StateVisitor::Hole::Pad }, { 0x444, 8, StateVisitor::Hole::Pad }, { 0x45e, 2, StateVisitor::Hole::Pad }, { 0x462, 14, StateVisitor::Hole::Pad }, { 0x4ad, 3, StateVisitor::Hole::Pad }, { 0x4b1, 3, StateVisitor::Hole::Pad } });
    //a player's handle, which is different on each machine for the same character
    serialize_handle(v, "parried_by_handle", a->parried_by_handle);
    v.blob_holes("unk_530", &a->unk_530, sizeof(a->unk_530), { { 0x1, 3, StateVisitor::Hole::Pad } });
    v.blob_holes("unk_548", &a->unk_548, 0x18, { { 0x2, 2, StateVisitor::Hole::Pad }, { 0xc, 12, StateVisitor::Hole::Pad } });
    v.end();
}

// ---- animation chain --------------------------------------------------------

//get_HvkAnim_AnimInfoArrayElem_for_animID @14043e940: the anim info for an anim id, searched through the character's loaded anibnds
typedef uint64_t (*get_HvkAnim_AnimInfoArrayElem_for_animID_t)(const ChrCtrl_AnimationQueue_field0x10* anims, int32_t animation_id);
static const uint64_t get_HvkAnim_AnimInfoArrayElem_for_animID_offset = 0x43e940;

// HvkAnim_AnimInfoArrayElem starts with its animation_id (Ghidra HvkAnim_AnimInfoArrayElem_). -1 for none, -2 if the
// pointer does not point at readable memory (it always should: the anibnd stays loaded for the character's lifetime)
static int32_t anim_info_id(uint64_t anim_info)
{
    if (anim_info == 0)
    {
        return -1;
    }
    const int32_t* id = sp::mem::pointer<int32_t>((void*)anim_info).resolve();
    if (id == NULL)
    {
        return -2;
    }
    return *id;
}

// A control's hkaAnimationBinding is the binding of the anim info it plays, found through the character's loaded anibnds
// (layout from get_HvkAnim_AnimInfoArrayElem_for_animID / HvkAnim_Find_AnimInfo_By_AnimId: field0x10.arry1[i] -> AnibndResCap,
// +0x48 HvkAnim, +0x28 info count, +0x30 info pointer array; an info is { int32 animation_id, pad, hkaAnimationBinding* }).
// Searched in the same order the game searches (last anibnd first), so an id resolves back to the same binding.
// -1 for no binding, -2 if no anim info of this character's has it.
static int32_t anim_id_of_binding(const ChrCtrl_AnimationQueue_field0x10* anims, uint64_t binding)
{
    if (binding == 0)
    {
        return -1;
    }
    if (anims == NULL || anims->arry1 == NULL)
    {
        return -2;
    }
    //Every save hashes every control, re-simulated frames included, so remember what has been found. A binding belongs to
    //one loaded animation for as long as it exists; the remembered anim info is checked again on every use, in case the
    //binding was freed and its address reused.
    static std::unordered_map<uint64_t, uint64_t> found;   //binding -> anim info
    auto hit = found.find(binding);
    if (hit != found.end() && *(const uint64_t*)(hit->second + 8) == binding)
    {
        return *(const int32_t*)hit->second;
    }
    for (int32_t i = (int32_t)anims->array1_len - 1; i >= 0; i--)
    {
        const uint64_t elem = (uint64_t)anims->arry1[i];
        const uint64_t rescap = elem != 0 ? *(const uint64_t*)elem : 0;
        const uint64_t hvkanim = rescap != 0 ? *(const uint64_t*)(rescap + 0x48) : 0;
        if (hvkanim == 0)
        {
            continue;
        }
        const int32_t count = *(const int32_t*)(hvkanim + 0x28);
        const uint64_t* infos = *(const uint64_t* const*)(hvkanim + 0x30);
        for (int32_t k = 0; k < count && infos != NULL; k++)
        {
            if (infos[k] != 0 && *(const uint64_t*)(infos[k] + 8) == binding)
            {
                found[binding] = infos[k];
                return *(const int32_t*)infos[k];
            }
        }
    }
    return -2;
}

// The character whose animation controls are being serialized (serialize_ChrCtrl_AnimationQueue sets it), for the bindings
static const ChrCtrl_AnimationQueue_field0x10* serialized_anims = NULL;

static void serialize_hkaAnimationControl(StateVisitor& v, const hkaAnimationControl* h)
{
    v.begin("hkaAnimationControl");
    v.field("unk_8", h->unk_8);
    v.field("unk_c", h->unk_c);
    v.field("curTimeInAnimation", h->curTimeInAnimation);
    v.field("weight", h->weight);
    v.length("field0x18_len", h->field0x18_len);
    v.length("field0x18_cap", h->field0x18_cap);
    v.blob("field0x18", h->field0x18, h->field0x18_len);   // copy memcpy's _len bytes
    v.length("field0x28_len", h->field0x28_len);
    v.length("field0x28_cap", h->field0x28_cap);
    v.blob("field0x28", h->field0x28, h->field0x28_len);
    // A loaded anim resource at a per-process address: compare which animation it binds instead
    const int32_t binding_anim = anim_id_of_binding(serialized_anims, h->HkaAnimationBinding);
    if (v.mode == StateVisitor::Mode::Apply)
    {
        int32_t theirs;
        if (v.apply_value("HkaAnimationBinding_animId", &theirs) && theirs != binding_anim)
        {
            uint64_t binding = 0;
            if (theirs >= 0)
            {
                const uint64_t info = serialized_anims != NULL
                    ? ((get_HvkAnim_AnimInfoArrayElem_for_animID_t)(Game::ds1_base + get_HvkAnim_AnimInfoArrayElem_for_animID_offset))(serialized_anims, theirs)
                    : 0;
                binding = info != 0 ? *(const uint64_t*)(info + 8) : 0;
                if (binding == 0)
                {
                    v.apply_problem("HkaAnimationBinding_animId", "anim " + std::to_string(theirs) + " has no binding on this machine (not loaded)");
                }
            }
            else if (theirs == -2)
            {
                v.apply_problem("HkaAnimationBinding_animId", "the sender's binding is in none of its character's anibnds");
            }
            if (theirs == -1 || binding != 0)
            {
                ((hkaAnimationControl*)h)->HkaAnimationBinding = binding;
            }
        }
    }
    else
    {
        v.field("HkaAnimationBinding_animId", binding_anim);
    }
    v.field("unk_48", h->unk_48);
    v.field("unk_4c", h->unk_4c);
    v.field("unk_50", h->unk_50);
    v.end();
}

static void serialize_hkaDefaultAnimationControl(StateVisitor& v, const hkaDefaultAnimationControl* h)
{
    v.begin("hkaDefaultAnimationControl");
    serialize_hkaAnimationControl(v, &h->HkaAnimationControl);
    v.blob("weight_region", &h->weight, 0x50);
    v.end();
}

static void serialize_hkaAnimatedSkeleton(StateVisitor& v, const hkaAnimatedSkeleton* h)
{
    v.begin("hkaAnimatedSkeleton");
    v.field("unk_8", h->unk_8);
    v.field("unk_c", h->unk_c);
    v.count("animCtrl_list", h->animCtrl_list_len);
    for (uint32_t i = 0; i < h->animCtrl_list_len; i++)
    {
        serialize_hkaDefaultAnimationControl(v, h->animCtrl_list[i]);
    }
    v.field("data_1", h->data_1);
    v.field("unk_38", h->unk_38);
    v.field("unk_3c", h->unk_3c);
    v.end();
}

static void serialize_ChrCtrl_AnimationQueue_field0x20(StateVisitor& v, const ChrCtrl_AnimationQueue_field0x20* f)
{
    v.begin("ChrCtrl_AnimationQueue_field0x20");
    v.blob("field0x8", f->field0x8, 0x30 * 64);
    v.blob("field0x8_lens", &f->field0x8_len, 8);
    v.blob("field0x18", f->field0x18, 0x30 * 64);
    v.blob("field0x18_lens", &f->field0x18_len, 8);
    v.blob("field0x28", f->field0x28, 4 * 64);
    v.blob("field0x28_lens", &f->field0x28_len, 0x10);
    v.blob("unk_48", &f->unk_48, 8);
    v.end();
}

static void serialize_ChrCtrl_AnimationQueue_field0x10(StateVisitor& v, const ChrCtrl_AnimationQueue_field0x10* f)
{
    v.begin("ChrCtrl_AnimationQueue_field0x10");
    v.length("array1_len", f->array1_len);
    v.length("array2_len", f->array2_len);
    // each element starts with its AnibndResCap*, a loaded resource at a per-process address
    for (size_t i = 0; i < f->array2_len; i++)
    {
        v.blob_holes("arry2", &f->arry2[i], sizeof(ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem), { { 0, 8, StateVisitor::Hole::Ptr } });
    }
    for (size_t i = 0; i < f->array1_len; i++)
    {
        v.ptr_index("arry1", f->arry1[i], f->arry2, sizeof(ChrCtrl_AnimationQueue_field0x10_field0x10arrayelem));
    }
    v.end();
}

static void serialize_ChrCtrl_AnimationQueueEntry(StateVisitor& v, const ChrCtrl_AnimationQueueEntry* e, const ChrCtrl_AnimationQueue_field0x10* anims)
{
    v.begin("ChrCtrl_AnimationQueueEntry");
    v.blob("unk_0", &e->unk_0, 8);
    serialize_hkaDefaultAnimationControl(v, e->defaultAnimationControl);
    // Points into a loaded anibnd, at a per-process address: compare the animation it names instead
    const int32_t anim_id = anim_info_id(e->HvkAnim_AnimInfoArrayElem);
    if (v.mode == StateVisitor::Mode::Apply)
    {
        int32_t theirs;
        if (v.apply_value("HvkAnim_AnimInfoArrayElem_animId", &theirs) && theirs != anim_id)
        {
            uint64_t info = 0;
            if (theirs >= 0)
            {
                info = ((get_HvkAnim_AnimInfoArrayElem_for_animID_t)(Game::ds1_base + get_HvkAnim_AnimInfoArrayElem_for_animID_offset))(anims, theirs);
                if (info == 0)
                {
                    v.apply_problem("HvkAnim_AnimInfoArrayElem_animId", "anim " + std::to_string(theirs) + " is not in this character's anibnds");
                }
            }
            ((ChrCtrl_AnimationQueueEntry*)e)->HvkAnim_AnimInfoArrayElem = info;
        }
    }
    else
    {
        v.field("HvkAnim_AnimInfoArrayElem_animId", anim_id);
    }
    v.blob("unk_28", &e->unk_28, 8);
    {
        // +0x30 is a heap pointer (seen 0x1bb471860 on one machine against 0x14cb84a40 on the other) whose presence follows the
        // entry's state: the start-state handshake has to clear it when the sender's entry has none (keeping this machine's
        // pointer next to the sender's entry state crashed the game), and cannot make one up when the sender has one.
        uint64_t* p30 = (uint64_t*)&e->unk_30;
        if (v.mode == StateVisitor::Mode::Apply)
        {
            uint8_t theirs;
            if (v.apply_value("unk_30_set", &theirs))
            {
                if (theirs == 0)
                {
                    *p30 = 0;
                }
                else if (*p30 == 0)
                {
                    v.apply_problem("unk_30_set", "the sender's entry has an object here and this machine's has none");
                }
            }
        }
        else
        {
            v.field("unk_30_set", (uint8_t)(*p30 != 0 ? 1 : 0));
        }
    }
    v.blob_holes("unk_38", (const uint8_t*)&e->unk_28 + 0x10, 0x40, { { 0x3, 1, StateVisitor::Hole::Pad }, { 0x11, 3, StateVisitor::Hole::Pad }, { 0x19, 3, StateVisitor::Hole::Pad }, { 0x3d, 3, StateVisitor::Hole::Pad } });
    v.end();
}

static void serialize_ChrCtrl_AnimationQueue(StateVisitor& v, const ChrCtrl_AnimationQueue* q)
{
    v.begin("ChrCtrl_AnimationQueue");
    v.length("array_length", q->array_length);
    v.field("unk_4", q->unk_4);
    v.count("arry", q->array_length);
    serialized_anims = q->field0x10;
    for (size_t i = 0; i < q->array_length; i++)
    {
        serialize_ChrCtrl_AnimationQueueEntry(v, &q->arry[i], q->field0x10);
    }
    serialize_ChrCtrl_AnimationQueue_field0x10(v, q->field0x10);
    //holds its own copies of the same controls (the saved tree does not share them), so it needs the bindings resolved too
    serialize_hkaAnimatedSkeleton(v, q->HkaAnimatedSkeleton);
    serialized_anims = NULL;
    serialize_ChrCtrl_AnimationQueue_field0x20(v, q->field0x20);
    v.blob("genderSpecificAnimationOffset_region", &q->genderSpecificAnimationOffset, 0x10);
    v.blob("unk_70_region", &q->unk_70, 0x10);
    v.field("unk_88", q->unk_88);
    v.blob("unk_a8", &q->unk_a8, 0x20);
    v.blob("unk_d8", &q->unk_d8, 0x18);
    v.end();
}

static void serialize_AnimationMediatorStateEntry(StateVisitor& v, const AnimationMediatorStateEntry* e)
{
    v.begin("AnimationMediatorStateEntry");
    v.blob("animationId_region", &e->animationId, 0x90);
    v.blob("data_1", e->data_1, sizeof(e->data_1));
    v.end();
}

static void serialize_AnimationQueue_Entry_sub1_field0x10(StateVisitor& v, const AnimationQueue_Entry_sub1_field0x10* f)
{
    v.begin("sub1_field0x10");
    v.field("parent_AnimationQueue_Entry_field0x10", f->parent_AnimationQueue_Entry_field0x10);
    v.field("unk_8", f->unk_8);
    v.end();
}

static void serialize_AnimationQueue_Entry_sub1(StateVisitor& v, const AnimationQueue_Entry_sub1* s)
{
    v.begin("AnimationQueue_Entry_sub1");
    // appliable: a saved sub1 always has 8 entries allocated, and loading allocates the game's array when it has none
    v.field("field0x10_cap", s->field0x10_cap);
    v.field("unk", s->unk);
    v.field("field0x10_len", s->field0x10_len);
    if (v.mode == StateVisitor::Mode::Apply && (s->field0x10_len > 8 || s->field0x10_cap > 8))
    {
        v.apply_problem("field0x10_len", "sender has " + std::to_string(s->field0x10_len) + " of " + std::to_string(s->field0x10_cap));
        ((AnimationQueue_Entry_sub1*)s)->field0x10_len = 0;
        ((AnimationQueue_Entry_sub1*)s)->field0x10_cap = 0;
    }
    for (size_t i = 0; i < s->field0x10_len; i++)
    {
        if (s->field0x10[i] != NULL)
        {
            serialize_AnimationQueue_Entry_sub1_field0x10(v, s->field0x10[i]);
        }
    }
    v.end();
}

static void serialize_AnimationQueue_Entry(StateVisitor& v, const AnimationQueue_Entry* e)
{
    v.begin("AnimationQueue_Entry");
    v.blob("unk_0", &e->unk_0, 8);
    // FUN_14043cbb0 copies each 0x20 byte record whole from one its caller built on the stack (FUN_14043a900, 0x14043aa09..):
    // +4 is a byte (loop) and +0x10/+0x11 are bytes, and +5..+7 and +0x12..+0x13 are never written there. They hold whatever was
    // on the stack, which differs between a live frame and a re-simulated one (seen as 0x3f80 vs 0 in +6..+7 in bows)
    for (size_t i = 0; i < 8; i++)
    {
        v.blob_holes("field0x10", &e->field0x10[i], sizeof(e->field0x10[i]),
            { { 0x5, 3, StateVisitor::Hole::Pad }, { 0x12, 2, StateVisitor::Hole::Pad } });
    }
    serialize_AnimationQueue_Entry_sub1(v, &e->sub1);
    v.blob("unk_140", &e->unk_140, 8);
    size_t len = ((uint64_t)e->chained_animations_array_end - (uint64_t)e->chained_animations_array_start) / 8;
    v.count("chained_animations_array", len);
    // Pointers into the character's TimeAct data: 12 byte records {event offset, start time, end time}. Every machine has
    // the same data at its own address (and its own copy per character), so the record is compared, not the pointer. On
    // APPLY the values go into copies: the receiver keeps its own pointers (a different record shows up in the verify).
    for (size_t i = 0; i < len; i++)
    {
        const uint8_t* rec = sp::mem::pointer<uint8_t>((void*)e->chained_animations_array_start[i]).resolve();
        uint32_t event_offset = 0xFFFFFFFF;
        float start = 0.0f, end = 0.0f;
        if (rec != NULL)
        {
            event_offset = *(const uint32_t*)rec;
            start = *(const float*)(rec + 4);
            end = *(const float*)(rec + 8);
        }
        v.field("chained_event_offset", event_offset);
        v.field("chained_start", start);
        v.field("chained_end", end);
    }
    v.blob("unk_168", &e->unk_168, 0x18);
    v.end();
}

static void serialize_AnimationQueue(StateVisitor& v, const AnimationQueue* q)
{
    v.begin("AnimationQueue");
    for (int i = 0; i < 6; i++) serialize_AnimationQueue_Entry(v, q->AnimationQueue_Entries[i]);
    v.end();
}

static void serialize_AnimationMediator(StateVisitor& v, const AnimationMediator* m)
{
    v.begin("AnimationMediator");
    for (int i = 0; i < 31; i++) serialize_AnimationMediatorStateEntry(v, &m->states_list[i]);
    serialize_AnimationQueue(v, m->animationQueue);
    v.blob("unk_1468", &m->unk_1468, 0x28);
    v.end();
}

// ---- WalkAnim_Twist ---------------------------------------------------------

static void serialize_WalkAnim_Twist_Field0x228Elem_field0x10elem(StateVisitor& v, const WalkAnim_Twist_Field0x228Elem_field0x10elem* e)
{
    v.begin("Field0x228Elem_field0x10elem");
    v.field("unk_0", e->unk_0);
    v.field("unk_4", e->unk_4);
    v.field("unk_8", e->unk_8);
    v.field("unk_c", e->unk_c);
    v.end();
}

static void serialize_WalkAnim_Twist_Field0x228Elem(StateVisitor& v, const WalkAnim_Twist_Field0x228Elem* f)
{
    v.begin("WalkAnim_Twist_Field0x228Elem");
    // The capacity is allocation, not state: the game allocates the 8 entry array the first time it needs it, so two
    // machines' copies of one character can differ in it. Only the entries in use are compared and applied.
    v.excluded("field0x10_cap", sizeof(f->field0x10_cap));
    v.field("unk", f->unk);
    v.field("field0x10_len", f->field0x10_len);
    if (v.mode == StateVisitor::Mode::Apply)
    {
        // a saved copy always has the 8 entry array (init_WalkAnim_Twist_Field0x228Elem); loading allocates the game's
        WalkAnim_Twist_Field0x228Elem* m = (WalkAnim_Twist_Field0x228Elem*)f;
        if (m->field0x10_len > 8)
        {
            v.apply_problem("field0x10_len", "sender has " + std::to_string(m->field0x10_len));
            m->field0x10_len = 0;
        }
        else if (m->field0x10_len > m->field0x10_cap)
        {
            m->field0x10_cap = 8;
        }
        for (size_t i = 0; i < m->field0x10_len; i++)
        {
            if (m->field0x10[i] == NULL)
            {
                m->field0x10[i] = (WalkAnim_Twist_Field0x228Elem_field0x10elem*)malloc_(sizeof(WalkAnim_Twist_Field0x228Elem_field0x10elem));
                memset(m->field0x10[i], 0, sizeof(WalkAnim_Twist_Field0x228Elem_field0x10elem));
            }
        }
    }
    for (size_t i = 0; i < f->field0x10_len; i++)
    {
        if (f->field0x10[i] != NULL)
        {
            v.field("slot_present", true);
            serialize_WalkAnim_Twist_Field0x228Elem_field0x10elem(v, f->field0x10[i]);
        }
        else
        {
            v.field("slot_present", false);
        }
    }
    v.end();
}

static void serialize_WalkAnim_Twist(StateVisitor& v, const WalkAnim_Twist* w)
{
    v.begin("WalkAnim_Twist");
    v.padding("unk_8", &w->unk_8, sizeof(w->unk_8));   // as SpinJoint
    v.blob("walkF_region", &w->walkF, 0x1b8);
    v.blob("unk_1d8", &w->unk_1d8, 16);
    serialize_SpinJoint(v, w->Upper_Root_Joint);
    serialize_SpinJoint(v, w->master_joint);
    serialize_SpinJoint(v, w->neck_joint);
    v.blob("turn_lower_body_region", &w->turn_lower_body, 0x28);
    serialize_WalkAnim_Twist_Field0x228Elem(v, &w->walkAnim_Twist_Field0x228Elem);
    v.blob_holes("unk_258", &w->unk_258, 0x48, { { 0x2c, 4, StateVisitor::Hole::Pad } });
    v.end();
}

// ---- ChrCtrl / PlayerCtrl ---------------------------------------------------

static void serialize_ChrCtrl(StateVisitor& v, const ChrCtrl* c)
{
    v.begin("ChrCtrl");
    //Padding: init_NS_FRPG::ChrCtrl (1403782c0) never writes +0x8 and Ghidra has no field there. It keeps what the
    //allocator left: null, or on a remote character a pointer to a live NS_FRPG::FgModel (the face model) from an
    //earlier use of the same memory, which is why it looked like state that only the remote copy has.
    v.padding("unk_8", &c->unk_8, sizeof(c->unk_8));
    serialize_ChrCtrl_AnimationQueue(v, c->animationQueue);
    serialize_AnimationMediator(v, c->animationMediator);
    serialize_HavokChara(v, c->havokChara);
    serialize_FrpgRagdollIns(v, c->ragdollIns);
    serialize_ActionCtrl(v, c->actionctrl);
    // +0x80: one byte; +0x81..+0x87 are a gap in the Ghidra layout that holds the heap's fill
    v.blob_holes("unk_80", &c->unk_80, 8, { { 1, 7, StateVisitor::Hole::Pad } });
    // +0xa0 and +0xd0 (0x10 and 0x40 here) are two 3x4 float transforms, compared by value
    v.blob_holes("unk_90", &c->unk_90, 0x118, { { 0x8, 8, StateVisitor::Hole::Pad }, { 0x79, 7, StateVisitor::Hole::Pad }, { 0xa8, 4, StateVisitor::Hole::Pad }, { 0xe0, 4, StateVisitor::Hole::Pad }, { 0xf0, 32, StateVisitor::Hole::Pad }, { 0x113, 5, StateVisitor::Hole::Pad } });
    serialize_WalkAnim_Twist(v, c->walkAnim_Twist);
    v.blob_holes("movement_enabled_region", &c->movement_enabled, 0xe0, { { 0x2, 2, StateVisitor::Hole::Pad }, { 0x6e, 2, StateVisitor::Hole::Pad }, { 0xa2, 6, StateVisitor::Hole::Pad }, { 0xa8, 8, StateVisitor::Hole::Ptr }, { 0xc1, 15, StateVisitor::Hole::Pad } });
    v.blob_holes("MapHitDisableDebugging_region", &c->MapHitDisableDebugging, 0x60, { { 0x3, 1, StateVisitor::Hole::Pad }, { 0x21, 3, StateVisitor::Hole::Pad }, { 0x4d, 1, StateVisitor::Hole::Pad }, { 0x4f, 1, StateVisitor::Hole::Pad }, { 0x55, 3, StateVisitor::Hole::Pad }, { 0x5c, 4, StateVisitor::Hole::Pad } });
    v.end();
}

static void serialize_FootIK(StateVisitor& v, const char* name, const FootIK* f)
{
    v.begin(name);
    v.field("present", f->saved_present);
    if (f->saved_present)
    {
        // skips the pointers: owner/solver/animation queue/raycast (0x0-0x28), the Setup's skeleton (0x50) and the raycast interface (0x148)
        const uint8_t* b = (const uint8_t*)f;
        v.blob("state_28", b + 0x28, 0x50 - 0x28);
        v.blob_holes("state_58", b + 0x58, 0x148 - 0x58, { { 0x88, 8, StateVisitor::Hole::Ptr }, { 0xa8, 8, StateVisitor::Hole::Ptr }, { 0xc8, 8, StateVisitor::Hole::Ptr }, { 0xd0, 8, StateVisitor::Hole::Ptr } });
        v.blob("state_150", b + 0x150, FootIK_size - 0x150);
        // the solver after its header and its Setup's skeleton pointer
        v.blob("solver_state", f->saved_solver + 0x18, FootPlacementIkSolver_size - 0x18);
    }
    v.end();
}

static void serialize_PlayerCtrl(StateVisitor& v, const PlayerCtrl* p)
{
    v.begin("PlayerCtrl");
    serialize_ChrCtrl(v, &p->chrCtrl);
    v.blob("unk_300", &p->unk_300, 8);
    serialize_TurnAnim(v, p->turnAnim);
    serialize_ArrowTurnAnim(v, p->arrowTurnAnim);
    serialize_FootIK(v, "footIK_right", p->footIK_right);
    serialize_FootIK(v, "footIK_left", p->footIK_left);
    v.blob("unk_330", &p->unk_330, 8);
    v.blob_holes("movement_related_flags_region", &p->movement_related_flags, 24, { { 0x1, 3, StateVisitor::Hole::Pad }, { 0x9, 3, StateVisitor::Hole::Pad }, { 0x14, 4, StateVisitor::Hole::Pad } });
    v.end();
}

// ---- ChrIns -----------------------------------------------------------------

static void serialize_ChrIns(StateVisitor& v, const ChrIns* c)
{
    v.begin("ChrIns");
    {
        const ChrModel* m = c->chrModel;
        v.begin("ChrModel");
        v.blob("world_matrix", m->world_matrix, sizeof(m->world_matrix));
        const MdlMtx* b = m->bones();
        v.count("bones", b->bone_count);
        if (b->bone_count > 0) v.blob("bone_matrices", b->bone_matrices, (size_t)b->bone_count * 0x30);
        v.end();
    }
    serialize_PlayerCtrl(v, c->playerCtrl);
    serialize_PadManipulator(v, c->padManipulator);
    v.field("CharaInitParamID", c->CharaInitParamID);
    v.blob("unk_16c", &c->unk_16c, 0x10);
    v.blob("lowerThrowAnim", &c->lowerThrowAnim, sizeof(c->lowerThrowAnim));
    v.blob("upperThrowAnim", &c->upperThrowAnim, sizeof(c->upperThrowAnim));
    v.begin("EquippedWeaponData");
    v.field("WeaponStyle", c->equippedWeaponData->WeaponStyle);
    for (int i = 0; i < 3; i++) v.field("WepmotionCategories", c->equippedWeaponData->WepmotionCategories[i]);
    v.end();
    v.field("lockedOn", c->lockedOn);
    for (int i = 0; i < 4; i++) v.field("lockon_position", c->lockon_position[i]);
    v.field("curToughness", c->curToughness);
    v.field("maxToughness", c->maxToughness);
    v.field("toughnessUnk1", c->toughnessUnk1);
    v.field("toughnessRefillTimer", c->toughnessRefillTimer);
    v.field("toughnessUnk2", c->toughnessUnk2);
    v.field("curSelectedMagicId", c->curSelectedMagicId);
    v.blob("curUsedItem", &c->curUsedItem, sizeof(c->curUsedItem));
    v.field("current_attack_type", c->current_attack_type);
    v.field("unk_1e0", c->unk_1e0);
    serialize_SpecialEffect(v, c->specialEffects);
    serialize_QwcSpEffectEquipCtrl(v, c->qwcSpEffectEquipCtrl);
    v.blob_holes("unk_288", &c->unk_288, 0x1d, { { 0x9, 7, StateVisitor::Hole::Pad }, { 0x10, 8, StateVisitor::Hole::Ptr } });
    if (c->pendingAttackInfo)
    {
        v.field("pendingAttackInfo_present", true);
        serialize_AttackInfo(v, c->pendingAttackInfo);
    }
    else
    {
        v.field("pendingAttackInfo_present", false);
    }
    {
        //ChrIns+0x2a5 bit 4: the character's bounding sphere is inside this machine's camera frustum (FUN_14036e8d0, the
        //update-rate pass), so it is per-machine view state: compared and applied without it
        uint8_t* view = (uint8_t*)&c->unk_288 + 0x1d;
        if (v.mode == StateVisitor::Mode::Apply)
        {
            uint8_t theirs;
            if (v.apply_value("flags_2a5", &theirs))
            {
                *view = (uint8_t)((*view & 0x10) | (theirs & ~0x10));
            }
        }
        else
        {
            v.field("flags_2a5", (uint8_t)(*view & ~0x10));
        }
    }
    v.blob("unk_2a6", (const uint8_t*)&c->unk_288 + 0x1e, 2);
    {
        //ChrIns+0x2a8 bit 3 is UI state: Handle_FloatingMultiplayHpBars sets it (through FUN_142a55a30) while this machine's
        //camera shows the character's floating HP bar, so it is left out of the comparison and never applied
        uint8_t* flags = (uint8_t*)&c->unk_288 + 0x20;
        if (v.mode == StateVisitor::Mode::Apply)
        {
            uint8_t theirs;
            if (v.apply_value("flags_2a8", &theirs))
            {
                *flags = (uint8_t)((*flags & 0x08) | (theirs & ~0x08));
            }
        }
        else
        {
            v.field("flags_2a8", (uint8_t)(*flags & ~0x08));
        }
    }
    v.blob_holes("unk_2a9", (const uint8_t*)&c->unk_288 + 0x21, 0x27, { { 0x2, 1, StateVisitor::Hole::Pad }, { 0xb, 12, StateVisitor::Hole::Pad } });
    serialize_ChrIns_field0x2c8(v, c->field0x2c8);
    v.blob("unk_2d8", &c->unk_2d8, 8);
    // 0x2e0: the character's current damage entries, 8 x { int32 entry id, uint8 (always 0 so far), 3 bytes never written }
    for (int i = 0; i < 8; i++)
    {
        const uint8_t* rec = c->unk_2e0 + i * 8;
        uint32_t id;
        memcpy(&id, rec, 4);
        serialize_DamageEntry_ref(v, "damage_entry", id);
        v.field("damage_entry_flag", rec[4]);
        v.padding("damage_entry_pad", rec + 5, 3);
    }
    v.blob_holes("unk_320", &c->unk_320, 0x50, { { 0x42, 2, StateVisitor::Hole::Pad }, { 0x45, 3, StateVisitor::Hole::Pad } });
    serialize_map_part_link(v, "floor_part", &c->hitins_1);
    serialize_map_part_link(v, "first_landing_part", &c->hitins_2);
    v.blob("unk_380", &c->unk_380, 8);
    serialize_ChrAttachSys(v, &c->chrattachsys);
    v.field("curHp", c->curHp);
    v.field("maxHp", c->maxHp);
    v.field("curMp", c->curMp);
    v.field("maxMp", c->maxMp);
    v.field("curSp", c->curSp);
    v.field("maxSp", c->maxSp);
    v.field("damage_taken_scalar", c->damage_taken_scalar);
    v.blob("unk_404", c->unk_404, sizeof(c->unk_404));
    v.field("PoisonResist", c->PoisonResist);
    v.field("ToxicResist", c->ToxicResist);
    v.field("BleedResist", c->BleedResist);
    v.field("CurseResist", c->CurseResist);
    v.field("resistPoisonTotal", c->resistPoisonTotal);
    v.field("resistPlagueTotal", c->resistPlagueTotal);
    v.field("resistBleedingTotal", c->resistBleedingTotal);
    v.field("resistCurseTotal", c->resistCurseTotal);
    v.blob("unk_438", c->unk_438, sizeof(c->unk_438));
    serialize_EntityThrowAnimationStatus(v, c->throw_animation_info);
    v.blob_holes("unk_450", &c->unk_450, 0x18, { { 0x4, 4, StateVisitor::Hole::Pad }, { 0x11, 3, StateVisitor::Hole::Pad } });
    v.blob_holes("unk_470", &c->unk_470, 0x50, { { 0xd, 3, StateVisitor::Hole::Pad }, { 0x45, 3, StateVisitor::Hole::Pad } });
    v.blob_holes("unk_4d8", &c->unk_4d8, 0x18, { { 0x8, 8, StateVisitor::Hole::Ptr } });
    //+0x44 (ChrIns+0x55c) is ActionCtrl::messageID_for_events as the character step copies it (0x140320235): the event
    //scripts' "who did this" id, which is the attacker's entity id only when the attacker is this machine's own player
    //(10000) and -1 otherwise. Entity ids are per machine (PlayerIns_GetEntityId) and event state is out of scope, so it
    //is copied but not compared.
    v.blob_holes("unk_518", &c->unk_518, 0x58, { { 0x34, 4, StateVisitor::Hole::Pad }, { 0x40, 4, StateVisitor::Hole::Pad }, { 0x44, 4, StateVisitor::Hole::Pad } });
    v.end();
}

// ---- top level --------------------------------------------------------------

void serialize_PlayerIns(StateVisitor& v, const PlayerIns* p)
{
    v.begin("PlayerIns");
    serialize_ChrIns(v, &p->chrins);
    serialize_PlayerGameData(v, p->playergamedata);
    v.blob_holes("data_0", p->data_0, sizeof(p->data_0), { { 0x5, 11, StateVisitor::Hole::Pad }, { 0x115, 3, StateVisitor::Hole::Pad }, { 0x13c, 4, StateVisitor::Hole::Pad }, { 0x154, 12, StateVisitor::Hole::Pad }, { 0x17d, 3, StateVisitor::Hole::Pad }, { 0x199, 3, StateVisitor::Hole::Pad }, { 0x1a0, 4, StateVisitor::Hole::Pad }, { 0x1a9, 7, StateVisitor::Hole::Pad }, { 0x1c1, 15, StateVisitor::Hole::Pad } });
    v.blob_holes("unk_7a8", &p->unk_7a8, 8, { { 0x1, 3, StateVisitor::Hole::Pad } });
    v.field("TimeDelayForRollRecalc", p->TimeDelayForRollRecalc);
    // the host's timer for the type 17 net message (PlayerIns_ComputeChanges), which rollback does not send; it only starts once a
    // live-only step has set up the player's session data
    v.excluded("unk_7b4", sizeof(p->unk_7b4));
    v.blob_holes("unk_7d0", &p->unk_7d0, 8, { { 0x1, 3, StateVisitor::Hole::Pad } });
    serialize_RingEquipCtrl(v, p->ringequipctrl);
    serialize_WeaponEquipCtrl(v, p->weaponequipctrl);
    serialize_ProEquipCtrl(v, p->proequipctrl);
    v.field("curSelectedMagicId", p->curSelectedMagicId);
    v.blob("curUsedItem", &p->curUsedItem, sizeof(p->curUsedItem));
    v.field("override_itemId", p->override_itemId);
    v.field("override_equipped_magicId", p->override_equipped_magicId);
    v.field("using_override", p->using_override);
    v.field("unk_834", p->unk_834);
    serialize_ChrAsm(v, p->chrasm);
    // chrAsmModelRes intentionally skipped (copy_PlayerIns skips it; redrawn each frame)
    serialize_ChrAsmModel(v, p->chrAsmModel);
    v.blob_holes("headSize_region", &p->headSize, 24, { { 0x14, 4, StateVisitor::Hole::Pad } });
    v.blob_holes("unk_880", &p->unk_880, 0x50, { { 0x1, 39, StateVisitor::Hole::Pad }, { 0x41, 3, StateVisitor::Hole::Pad }, { 0x4c, 4, StateVisitor::Hole::Pad } });
    v.blob_holes("data_5", p->data_5, sizeof(p->data_5), { { 0x0, 64, StateVisitor::Hole::Pad }, { 0x41, 3, StateVisitor::Hole::Pad } });
    v.blob_holes("data_5a", p->data_5a, sizeof(p->data_5a), { { 0x0, 2, StateVisitor::Hole::Pad }, { 0x16, 4, StateVisitor::Hole::Pad }, { 0x21, 5, StateVisitor::Hole::Pad }, { 0x2e, 24, StateVisitor::Hole::Pad } });
    v.blob_holes("data_6", p->data_6, sizeof(p->data_6), { { 0x0, 8, StateVisitor::Hole::Pad }, { 0x9, 15, StateVisitor::Hole::Pad } });
    v.end();
}

uint64_t hash_PlayerIns(PlayerIns* p)
{
    StateVisitor v(StateVisitor::Mode::Hash);
    serialize_PlayerIns(v, p);
    return v.digest();
}

std::string print_PlayerIns(PlayerIns* to)
{
    StateVisitor v(StateVisitor::Mode::Print);
    serialize_PlayerIns(v, to);
    return v.text();
}
