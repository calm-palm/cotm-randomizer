#include <stdio.h>
#include "menu.h"

static void displayMenu(struct seed_options *options);
static void balanceOptionMenu(struct seed_options *options);
static void displayBalanceChangesMenu(struct seed_options *options);
static int setMenuNumber(void);

// This is a naive implementation that asssumes the user, approaching the menu with goodwill, does not want to crash the program
void optionMenu(struct seed_options *options)
{
    int selection = MENU_NONE;
    int key_number;

    while (selection != MENU_COMPLETED)
    {
        displayMenu(options);
        scanf("%d", &selection);

        if (selection == MENU_CLEANSING)
        {
            options->ignoreCleansing = !options->ignoreCleansing;
        }
        else if (selection == MENU_AUTORUN)
        {
            options->applyAutoRunPatch = !options->applyAutoRunPatch;
        }
        else if (selection == MENU_NODSSGLITCH)
        {
            options->applyNoDSSGlitchPatch = !options->applyNoDSSGlitchPatch;
        }
        else if (selection == MENU_BREAKIRONMAIDENS)
        {
            options->breakIronMaidens = !options->breakIronMaidens;
        }
        else if (selection == MENU_SETKEYSREQUIRED)
        {
            key_number = setMenuNumber();

            if (key_number > options->lastKeyAvailable)
            {
                printf("\nWarning: The number of keys required to open the door may not be greater than the number placed.\nThe number required has not been changed.\n\n");
            }
            else
            {
                options->lastKeyRequired = key_number;
            }
        }
        else if (selection == MENU_SETKEYSAVAILABLE)
        {
            key_number = setMenuNumber();
            options->lastKeyAvailable = key_number;
        }
        else if (selection == MENU_DISABLEITEMRANDO)
        {
            options->doNotRandomizeItems = !options->doNotRandomizeItems;
        }
        else if (selection == MENU_TIEREDITEMSMODE)
        {
            options->tieredItemsMode = !options->tieredItemsMode;
        }
        else if (selection == MENU_BALANCECHANGES)
        {
            balanceOptionMenu(options);
        }
        else if (selection == MENU_SPEEDDASH)
        {
            options->applyAllowSpeedDash = !options->applyAllowSpeedDash;
        }
        else if (selection == MENU_HALVEDSSCARDS)
        {
            options->halveDSSCards = !options->halveDSSCards;
        }
        else if (selection == MENU_ALWAYSPLUTOGRIFFIN)
        {
            options->alwaysRandPlutoGriffin = !options->alwaysRandPlutoGriffin;
        }
        else if (selection == MENU_COUNTDOWN)
        {
            options->countdown = !options->countdown;
        }
        else if (selection == MENU_SUBWEAPONSHUFFLE)
        {
            options->subweaponShuffle = !options->subweaponShuffle;
        }
        else if (selection == MENU_OOPSONLYTWO)
        {
            options->oopsOnlyTwo = !options->oopsOnlyTwo;
        }
        else if (selection == MENU_NOMPDRAIN)
        {
            options->noMPDrain = !options->noMPDrain;
        }
        else if (selection == MENU_ALLBOSSES)
        {
            options->allBossesRequired = !options->allBossesRequired;
        }
        else if (selection == MENU_ALLBOSSESANDBATTLEARENA)
        {
            options->allBossesAndBattleArenaRequired = !options->allBossesAndBattleArenaRequired;
        }
        else if (selection == MENU_DSSRUNSPEED)
        {
            options->dssRunSpeed = !options->dssRunSpeed;
        }
        else if (selection == MENU_SKIPCUTSCENES)
        {
            options->skipCutscenes = !options->skipCutscenes;
        }
        else if (selection == MENU_SKIPMAGICITEMTUTORIALS)
        {
            options->skipMagicItemTutorials = !options->skipMagicItemTutorials;
        }
        else if (selection == MENU_NERFROCWING)
        {
            options->nerfRocWing = !options->nerfRocWing;
        }
        else if (selection == MENU_BATTLEARENAMUSIC)
        {
            options->battleArenaMusic = !options->battleArenaMusic;
        }
    }

    // Flush the input buffer
    while ((getchar()) != '\n');
}

static void balanceOptionMenu(struct seed_options *options)
{
    int selection = MENU_NONE;

    while (selection != MENU_COMPLETED)
    {
        displayBalanceChangesMenu(options);
        scanf("%d", &selection);

        if (selection == BALMENU_BUFFFAMILIARS)
        {
            options->applyBuffFamiliars = !options->applyBuffFamiliars;
        }
        else if (selection == BALMENU_BUFFSUBWEAPONS)
        {
            options->applyBuffSubweapons = !options->applyBuffSubweapons;
        }
        else if (selection == BALMENU_BUFFSHOOTER)
        {
            options->applyShooterStrength = !options->applyShooterStrength;
        }
    }

    // Don't flush the inner input buffer
    // while ((getchar()) != '\n');
}

static void displayMenu(struct seed_options *options)
{
    char checked[] = "*";
    char unchecked[] = " ";

    printf("Enter the number associated with the optional setting below and then press enter to toggle its activation.\n");
    printf("When you wish to finalize your settings, type \"0\" and then press enter to proceed.\n\n");

    printf("[%s] 1. Ignore Cleansing when placing magic items. You may be required to traverse Underground Waterway without Cleansing.\n", options->ignoreCleansing ? checked : unchecked);
    printf("[%s] 2. Enable permanent dash. You will always have the effect of Dash Boots applied without needing to double tap direction inputs.\n", options->applyAutoRunPatch ? checked : unchecked);
    printf("[%s] 3. Disable switching to DSS effects from unobtained cards. You will not be able to use the DSS glitch.\n", options->applyNoDSSGlitchPatch ? checked : unchecked);
    printf("[%s] 4. Break Iron Maidens from the beginning of the game. You will not be required to press the button.\n", options->breakIronMaidens ? checked : unchecked);
    printf("[%d] 5. Set number of Last Keys required to open the door to the Ceremonial Room.\n", options->lastKeyRequired);
    printf("[%d] 6. Set number of Last Keys to be placed on pedestals.\n", options->lastKeyAvailable);
    printf("[%s] 7. Disable item randomization. Enemies will drop their default items.\n", options->doNotRandomizeItems ? checked : unchecked);
    printf("[%s] 8. Split item drops into three tiers, assigned to enemies based on HP ranges. Any rare items assigned to bosses are exclusive to them.\n", options->tieredItemsMode ? checked : unchecked);
    printf("[%s] 9. Select optional balance changes. Starred when any optional balance change is enabled.\n", (options->applyBuffFamiliars || options->applyBuffSubweapons || options->applyShooterStrength) ? checked : unchecked);
    printf("[%s] 10. Allow activating Pluto + Griffin (increased speed) even when the cards are not obtained.\n", options->applyAllowSpeedDash ? checked : unchecked);
    printf("[%s] 11. Halve the number of placed DSS cards. You will not be able to obtain all DSS cards. Cards could randomly be skewed to action or attribute.\n", options->halveDSSCards ? checked : unchecked);
    printf("[%s] 12. Ensure the Pluto and Griffin cards are placed when the DSS card count is halved.\n", options->alwaysRandPlutoGriffin ? checked : unchecked);
    printf("[%s] 13. Display a counter on the HUD showing the number of magic items and cards remaining in the current area.\n", options->countdown ? checked : unchecked);
    printf("[%s] 14. Randomize which sub-weapon is in which sub-weapon location. The numbers of sub-weapons present in the original game are preserved. Subweapons are only placed in locations that already had a sub-weapon.\n", options->subweaponShuffle ? checked : unchecked);
    printf("[%s] 15. Randomly populate the 96 sub-weapon candles with 48 copies of two different sub-weapons (overrides option 14, the sub-weapon shuffle).\n", options->oopsOnlyTwo ? checked : unchecked);
    printf("[%s] 16. Disable the Battle Arena's MP drain effect. You will be able to use DSS in the Battle Arena without MP restoring items.\n", options->noMPDrain ? checked : unchecked);
    printf("[%s] 17. All bosses mode. A Last Key will be placed behind every boss except Dracula. All eight will be required. The other Last Key settings will be ignored.\n", options->allBossesRequired ? checked : unchecked);
    printf("[%s] 18. All bosses + Battle Arena mode. Same as previous, except a ninth key will be placed at the end of Battle Arena. The other Last Key settings will be ignored.\n", options->allBossesAndBattleArenaRequired ? checked : unchecked);
    printf("[%s] 19. Patch DSS run speed increase. The Pluto and Griffin DSS card speed increase will apply even when jumping.\n", options->dssRunSpeed ? checked : unchecked);
    printf("[%s] 20. Skip cutscenes. Cutscenes will proceed without dialogue.\n", options->skipCutscenes ? checked : unchecked);
    printf("[%s] 21. Skip Magic Item tutorials. Magic Items will no longer provide guidance on item use when obtained.\n", options->skipMagicItemTutorials ? checked : unchecked);
    printf("[%s] 22. Nerf the Roc Wing. Roc Wing will be less effective while Double or Kick Boots have not yet been obtained. Read the guide for details.\n", options->nerfRocWing ? checked : unchecked);
    printf("[%s] 23. Add Battle Arena Music. Music will be added to the Battle Arena. This could cause framerate drops in certain rooms.\n", options->battleArenaMusic ? checked : unchecked);

    printf("\n>");
}

static void displayBalanceChangesMenu(struct seed_options *options)
{
    char checked[] = "*";
    char unchecked[] = " ";

    printf("Enter the number associated with the optional balance change below and then press enter to toggle its activation.\n");
    printf("When you wish you return to the previous menu, type \"0\" and then press enter.\n\n");

    printf("[%s] 1. Doubles the damage dealt by projectiles fired by familiars.\n", options->applyBuffFamiliars ? checked : unchecked);
    printf("[%s] 2. Increase regular and Shooter mode damage for some sub-weapons and corresponding item crush attacks.\n", options->applyBuffSubweapons ? checked : unchecked);
    printf("[%s] 3. Increase the Shooter mode base strength and strength per level to match Vampirekiller.\n", options->applyShooterStrength ? checked : unchecked);
    
    printf("\n>");
}

static int setMenuNumber(void)
{
    int selection = MENU_NONE;

    while (selection > MENU_KEY_MAXIMUM || selection < MENU_KEY_MINIMUM)
    {
        printf("\nEnter a selection between %i and %i:\n\n>", MENU_KEY_MINIMUM, MENU_KEY_MAXIMUM);
        scanf("%d", &selection);
    }

    return selection;
}