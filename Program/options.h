#ifndef _OPTIONS_H_
#define _OPTIONS_H_

#include <stdbool.h>

struct seed_options {
    bool ignoreCleansing;
    bool applyAutoRunPatch;
    bool applyNoDSSGlitchPatch;
    bool applyAllowSpeedDash;
    bool breakIronMaidens;
    int lastKeyRequired;
    int lastKeyAvailable;
    bool applyBuffFamiliars;
    bool applyBuffSubweapons;
    bool applyShooterStrength;
    bool doNotRandomizeItems;
    bool tieredItemsMode;
    bool halveDSSCards;
    bool alwaysRandPlutoGriffin;
    bool countdown;
    bool subweaponShuffle;
    bool oopsOnlyTwo;
    bool noMPDrain;
    bool allBossesRequired;
    bool allBossesAndBattleArenaRequired;
    bool dssRunSpeed;
    bool skipCutscenes;
    bool skipMagicItemTutorials;
    bool nerfRocWing;
    bool battleArenaMusic;
};

#endif
