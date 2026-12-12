/*
 * Copyright (C) 2016+ AzerothCore <www.azerothcore.org>, released under GNU AGPL v3 license: https://github.com/azerothcore/azerothcore-wotlk/blob/master/LICENSE-AGPL3
 */

#include "Player.h"
#include "ScriptMgr.h"

enum BlackUrn
{
    DATA_NIGHTBANE     = 10,  // karazhan.h on the Wave D core (was 11)
    NPC_NIGHTBANE      = 17225,
    ITEM_BLACKENED_URN = 24140
};

class go_blackened_urn_70 : public GameObjectScript
{
public:
    go_blackened_urn_70() : GameObjectScript("go_blackened_urn") { }

    //if we summon an entity instead of using a sort of invisible entity, we could unsummon boss on reset
    //right now that doesn't work because of how the urn works
    bool OnGossipHello(Player* player, GameObject* go) override
    {

        if (player->HasItemCount(ITEM_BLACKENED_URN, 1))
        {
            if (InstanceScript* pInstance = go->GetInstanceScript())
            {
                // Wave D: Nightbane is a boss slot, so its state comes from GetBossState (GetData always returned 0),
                // and the intro only starts on a living, unengaged Nightbane (review L12).
                if (pInstance->GetBossState(DATA_NIGHTBANE) == NOT_STARTED && !go->FindNearestCreature(NPC_NIGHTBANE, 40.0f))
                    if (Creature* cr = ObjectAccessor::GetCreature(*player, pInstance->GetGuidData(DATA_NIGHTBANE)))
                        if (cr->IsAlive() && !cr->IsInCombat() && cr->AI())
                            cr->AI()->DoAction(0 /*ACTION_START_INTRO */);
            }
        }
        else
        {
            player->SendSystemMessage("You must possess a Blackened Urn in order to summon Nightbane!");
        }
        return false;
    }
};

void AddSC_karazhan_70()
{
    new go_blackened_urn_70();
}