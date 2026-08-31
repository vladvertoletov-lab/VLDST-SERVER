#if defined _VLDST_CHARACTER_DB_INCLUDED
    #endinput
#endif
#define _VLDST_CHARACTER_DB_INCLUDED

stock VLDST_Character_Load(playerid)
{
    if (!PlayerLogged[playerid] || VLDST_DB == 0)
        return 0;

    new query[256];

    mysql_format(
        VLDST_DB,
        query,
        sizeof(query),
        "SELECT `id`,`skin`,`health`,`armour`,`pos_x`,`pos_y`,`pos_z`,`angle`,`interior`,`virtual_world` "
        "FROM `characters` WHERE `account_id`=%d LIMIT 1",
        PlayerAccountID[playerid]
    );

    mysql_tquery(
        VLDST_DB,
        query,
        "VLDST_OnCharacterLoaded",
        "d",
        playerid
    );

    return 1;
}

forward VLDST_OnCharacterLoaded(playerid);

public VLDST_OnCharacterLoaded(playerid)
{
    if (!IsPlayerConnected(playerid))
        return 1;

    new rows, fields;
    cache_get_data(rows, fields, VLDST_DB);

    if (!rows)
    {
        VLDST_Character_Reset(playerid);
        VLDST_Character_Create(playerid);
        return 1;
    }

    PlayerCharacterID[playerid] =
        cache_get_field_content_int(0, "id", VLDST_DB);

    PlayerCharacterSkin[playerid] =
        cache_get_field_content_int(0, "skin", VLDST_DB);

    PlayerCharacterHealth[playerid] =
        cache_get_field_content_float(0, "health", VLDST_DB);

    PlayerCharacterArmour[playerid] =
        cache_get_field_content_float(0, "armour", VLDST_DB);

    PlayerCharacterX[playerid] =
        cache_get_field_content_float(0, "pos_x", VLDST_DB);

    PlayerCharacterY[playerid] =
        cache_get_field_content_float(0, "pos_y", VLDST_DB);

    PlayerCharacterZ[playerid] =
        cache_get_field_content_float(0, "pos_z", VLDST_DB);

    PlayerCharacterAngle[playerid] =
        cache_get_field_content_float(0, "angle", VLDST_DB);

    PlayerCharacterInterior[playerid] =
        cache_get_field_content_int(0, "interior", VLDST_DB);

    PlayerCharacterWorld[playerid] =
        cache_get_field_content_int(0, "virtual_world", VLDST_DB);

    SendClientMessage(
        playerid,
        COLOR_GREEN,
        "Данные персонажа загружены из базы данных."
    );

    SpawnPlayer(playerid);

    return 1;
}

stock VLDST_Character_Create(playerid)
{
    if (VLDST_DB == 0)
        return 0;

    new name[MAX_PLAYER_NAME];
    new escaped[64];
    new query[512];

    GetPlayerName(playerid, name, sizeof(name));

    mysql_escape_string(
        name,
        escaped,
        VLDST_DB,
        sizeof(escaped)
    );

    mysql_format(
        VLDST_DB,
        query,
        sizeof(query),
        "INSERT INTO `characters` "
        "(`account_id`,`name`,`skin`,`health`,`armour`,`pos_x`,`pos_y`,`pos_z`,`angle`,`interior`,`virtual_world`) "
        "VALUES (%d,'%s',%d,%f,%f,%f,%f,%f,%f,%d,%d)",
        PlayerAccountID[playerid],
        escaped,
        PlayerCharacterSkin[playerid],
        PlayerCharacterHealth[playerid],
        PlayerCharacterArmour[playerid],
        PlayerCharacterX[playerid],
        PlayerCharacterY[playerid],
        PlayerCharacterZ[playerid],
        PlayerCharacterAngle[playerid],
        PlayerCharacterInterior[playerid],
        PlayerCharacterWorld[playerid]
    );

    mysql_tquery(
        VLDST_DB,
        query,
        "VLDST_OnCharacterCreated",
        "d",
        playerid
    );

    return 1;
}

forward VLDST_OnCharacterCreated(playerid);

public VLDST_OnCharacterCreated(playerid)
{
    if (!IsPlayerConnected(playerid))
        return 1;

    if (mysql_errno(VLDST_DB) != 0)
    {
        SendClientMessage(
            playerid,
            COLOR_RED,
            "Ошибка создания персонажа."
        );

        return 1;
    }

    VLDST_Character_Load(playerid);

    return 1;
}

stock VLDST_Character_Save(playerid)
{
    if (!PlayerLogged[playerid])
        return 1;

    if (PlayerAccountID[playerid] == 0)
        return 1;

    if (VLDST_DB == 0)
        return 1;

    VLDST_Character_ReadPosition(playerid);

    new query[768];

    mysql_format(
        VLDST_DB,
        query,
        sizeof(query),
        "UPDATE `characters` SET "
        "`skin`=%d,"
        "`health`=%f,"
        "`armour`=%f,"
        "`pos_x`=%f,"
        "`pos_y`=%f,"
        "`pos_z`=%f,"
        "`angle`=%f,"
        "`interior`=%d,"
        "`virtual_world`=%d "
        "WHERE `account_id`=%d LIMIT 1",
        PlayerCharacterSkin[playerid],
        PlayerCharacterHealth[playerid],
        PlayerCharacterArmour[playerid],
        PlayerCharacterX[playerid],
        PlayerCharacterY[playerid],
        PlayerCharacterZ[playerid],
        PlayerCharacterAngle[playerid],
        PlayerCharacterInterior[playerid],
        PlayerCharacterWorld[playerid],
        PlayerAccountID[playerid]
    );

    mysql_pquery(VLDST_DB, query);

    return 1;
}
