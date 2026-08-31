#if defined _VLDST_CHARACTER_INCLUDED
    #endinput
#endif
#define _VLDST_CHARACTER_INCLUDED

new PlayerCharacterID[MAX_PLAYERS];
new PlayerCharacterSkin[MAX_PLAYERS];

new Float:PlayerCharacterHealth[MAX_PLAYERS];
new Float:PlayerCharacterArmour[MAX_PLAYERS];

new Float:PlayerCharacterX[MAX_PLAYERS];
new Float:PlayerCharacterY[MAX_PLAYERS];
new Float:PlayerCharacterZ[MAX_PLAYERS];
new Float:PlayerCharacterAngle[MAX_PLAYERS];

new PlayerCharacterInterior[MAX_PLAYERS];
new PlayerCharacterWorld[MAX_PLAYERS];

stock VLDST_Character_Reset(playerid)
{
    PlayerCharacterID[playerid] = 0;
    PlayerCharacterSkin[playerid] = 23;

    PlayerCharacterHealth[playerid] = 100.0;
    PlayerCharacterArmour[playerid] = 0.0;

    PlayerCharacterX[playerid] = VLDST_SPAWN_X;
    PlayerCharacterY[playerid] = VLDST_SPAWN_Y;
    PlayerCharacterZ[playerid] = VLDST_SPAWN_Z;
    PlayerCharacterAngle[playerid] = VLDST_SPAWN_A;

    PlayerCharacterInterior[playerid] = 0;
    PlayerCharacterWorld[playerid] = 0;

    return 1;
}

stock VLDST_Character_ReadPosition(playerid)
{
    GetPlayerPos(
        playerid,
        PlayerCharacterX[playerid],
        PlayerCharacterY[playerid],
        PlayerCharacterZ[playerid]
    );

    GetPlayerFacingAngle(
        playerid,
        PlayerCharacterAngle[playerid]
    );

    PlayerCharacterHealth[playerid] = 100.0;
    PlayerCharacterArmour[playerid] = 0.0;

    GetPlayerHealth(
        playerid,
        PlayerCharacterHealth[playerid]
    );

    GetPlayerArmour(
        playerid,
        PlayerCharacterArmour[playerid]
    );

    PlayerCharacterInterior[playerid] =
        GetPlayerInterior(playerid);

    PlayerCharacterWorld[playerid] =
        GetPlayerVirtualWorld(playerid);

    PlayerCharacterSkin[playerid] =
        GetPlayerSkin(playerid);

    return 1;
}

stock VLDST_Character_Spawn(playerid)
{
    SetPlayerSkin(
        playerid,
        PlayerCharacterSkin[playerid]
    );

    SetPlayerInterior(
        playerid,
        PlayerCharacterInterior[playerid]
    );

    SetPlayerVirtualWorld(
        playerid,
        PlayerCharacterWorld[playerid]
    );

    SetPlayerPos(
        playerid,
        PlayerCharacterX[playerid],
        PlayerCharacterY[playerid],
        PlayerCharacterZ[playerid]
    );

    SetPlayerFacingAngle(
        playerid,
        PlayerCharacterAngle[playerid]
    );

    SetPlayerHealth(
        playerid,
        PlayerCharacterHealth[playerid]
    );

    SetPlayerArmour(
        playerid,
        PlayerCharacterArmour[playerid]
    );

    return 1;
}
