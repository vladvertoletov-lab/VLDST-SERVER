#if defined _VLDST_ACCOUNT_INCLUDED
    #endinput
#endif
#define _VLDST_ACCOUNT_INCLUDED

#define DIALOG_VLDST_AUTH       1000
#define DIALOG_VLDST_LOGIN      1001
#define DIALOG_VLDST_REGISTER   1002

new PlayerAccountID[MAX_PLAYERS];
new PlayerLogged[MAX_PLAYERS];

stock VLDST_Account_Reset(playerid)
{
    PlayerAccountID[playerid] = 0;
    PlayerLogged[playerid] = 0;

    return 1;
}

stock VLDST_Account_Logout(playerid)
{
    PlayerAccountID[playerid] = 0;
    PlayerLogged[playerid] = 0;

    return 1;
}

stock VLDST_Account_ShowAuth(playerid)
{
    ShowPlayerDialog(
        playerid,
        DIALOG_VLDST_AUTH,
        DIALOG_STYLE_LIST,
        "VLDST ROLEPLAY | Авторизация",
        "Войти в аккаунт\nСоздать аккаунт",
        "Выбрать",
        "Выход"
    );

    return 1;
}

stock VLDST_Account_ShowLogin(playerid)
{
    ShowPlayerDialog(
        playerid,
        DIALOG_VLDST_LOGIN,
        DIALOG_STYLE_PASSWORD,
        "VLDST ROLEPLAY | Вход",
        "Введите пароль:",
        "Войти",
        "Назад"
    );

    return 1;
}

stock VLDST_Account_ShowRegister(playerid)
{
    ShowPlayerDialog(
        playerid,
        DIALOG_VLDST_REGISTER,
        DIALOG_STYLE_PASSWORD,
        "VLDST ROLEPLAY | Регистрация",
        "Придумайте пароль:\n\nМинимум 4 символа.",
        "Создать",
        "Назад"
    );

    return 1;
}

stock VLDST_Account_Check(playerid)
{
    new name[MAX_PLAYER_NAME];
    new escaped[64];
    new query[256];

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
        "SELECT `id` FROM `accounts` WHERE `name`='%s' LIMIT 1",
        escaped
    );

    mysql_tquery(
        VLDST_DB,
        query,
        "VLDST_OnAccountCheck",
        "d",
        playerid
    );

    return 1;
}

forward VLDST_OnAccountCheck(playerid);
public VLDST_OnAccountCheck(playerid)
{
    if (!IsPlayerConnected(playerid))
        return 1;

    new rows, fields;
    cache_get_data(rows, fields, VLDST_DB);

    if (rows > 0)
    {
        VLDST_Account_ShowLogin(playerid);
    }
    else
    {
        VLDST_Account_ShowRegister(playerid);
    }

    return 1;
}

stock VLDST_Account_Register(playerid, const password[])
{
    new name[MAX_PLAYER_NAME];
    new escapedName[64];
    new escapedPassword[128];
    new query[512];

    GetPlayerName(playerid, name, sizeof(name));

    mysql_escape_string(
        name,
        escapedName,
        VLDST_DB,
        sizeof(escapedName)
    );

    mysql_escape_string(
        password,
        escapedPassword,
        VLDST_DB,
        sizeof(escapedPassword)
    );

    mysql_format(
        VLDST_DB,
        query,
        sizeof(query),
        "INSERT INTO `accounts` "
        "(`name`,`password_hash`,`money`,`bank`,`level`,`experience`) "
        "VALUES ('%s',SHA2('%s',256),%d,0,%d,%d)",
        escapedName,
        escapedPassword,
        VLDST_START_MONEY,
        VLDST_START_LEVEL,
        VLDST_START_EXP
    );

    mysql_tquery(
        VLDST_DB,
        query,
        "VLDST_OnAccountRegistered",
        "d",
        playerid
    );

    return 1;
}

forward VLDST_OnAccountRegistered(playerid);
public VLDST_OnAccountRegistered(playerid)
{
    if (!IsPlayerConnected(playerid))
        return 1;

    new rows, fields;
    cache_get_data(rows, fields, VLDST_DB);

    if (mysql_errno(VLDST_DB) != 0)
    {
        SendClientMessage(
            playerid,
            COLOR_RED,
            "Не удалось создать аккаунт. Попробуйте ещё раз."
        );

        VLDST_Account_ShowRegister(playerid);
        return 1;
    }

    VLDST_Account_LoginAfterRegister(playerid);

    return 1;
}

stock VLDST_Account_LoginAfterRegister(playerid)
{
    new name[MAX_PLAYER_NAME];
    new escaped[64];
    new query[256];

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
        "SELECT `id`,`money`,`level`,`experience` "
        "FROM `accounts` WHERE `name`='%s' LIMIT 1",
        escaped
    );

    mysql_tquery(
        VLDST_DB,
        query,
        "VLDST_OnAccountLoaded",
        "d",
        playerid
    );

    return 1;
}

stock VLDST_Account_Login(playerid, const password[])
{
    new name[MAX_PLAYER_NAME];
    new escapedName[64];
    new escapedPassword[128];
    new query[512];

    GetPlayerName(playerid, name, sizeof(name));

    mysql_escape_string(
        name,
        escapedName,
        VLDST_DB,
        sizeof(escapedName)
    );

    mysql_escape_string(
        password,
        escapedPassword,
        VLDST_DB,
        sizeof(escapedPassword)
    );

    mysql_format(
        VLDST_DB,
        query,
        sizeof(query),
        "SELECT `id`,`money`,`level`,`experience` "
        "FROM `accounts` "
        "WHERE `name`='%s' AND `password_hash`=SHA2('%s',256) "
        "LIMIT 1",
        escapedName,
        escapedPassword
    );

    mysql_tquery(
        VLDST_DB,
        query,
        "VLDST_OnAccountLoaded",
        "d",
        playerid
    );

    return 1;
}

forward VLDST_OnAccountLoaded(playerid);
public VLDST_OnAccountLoaded(playerid)
{
    if (!IsPlayerConnected(playerid))
        return 1;

    new rows, fields;
    cache_get_data(rows, fields, VLDST_DB);

    if (!rows)
    {
        SendClientMessage(
            playerid,
            COLOR_RED,
            "Неверный логин или пароль."
        );

        VLDST_Account_ShowLogin(playerid);
        return 1;
    }

    PlayerAccountID[playerid] =
        cache_get_field_content_int(0, "id", VLDST_DB);

    PlayerMoney[playerid] =
        cache_get_field_content_int(0, "money", VLDST_DB);

    PlayerLevel[playerid] =
        cache_get_field_content_int(0, "level", VLDST_DB);

    PlayerExperience[playerid] =
        cache_get_field_content_int(0, "experience", VLDST_DB);

    PlayerLogged[playerid] = 1;

    SendClientMessage(
        playerid,
        COLOR_GREEN,
        "Авторизация успешна. Добро пожаловать!"
    );

    SpawnPlayer(playerid);

    return 1;
}

stock VLDST_Account_Save(playerid)
{
    if (!PlayerLogged[playerid])
        return 1;

    new query[512];

    mysql_format(
        VLDST_DB,
        query,
        sizeof(query),
        "UPDATE `accounts` SET "
        "`money`=%d,"
        "`level`=%d,"
        "`experience`=%d,"
        "`last_login`=CURRENT_TIMESTAMP "
        "WHERE `id`=%d LIMIT 1",
        PlayerMoney[playerid],
        PlayerLevel[playerid],
        PlayerExperience[playerid],
        PlayerAccountID[playerid]
    );

    mysql_pquery(VLDST_DB, query);

    return 1;
}
