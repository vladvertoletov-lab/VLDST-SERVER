#include <a_samp>
#include <vldst/config>

#define COLOR_WHITE 0xFFFFFFFF
#define COLOR_PURPLE 0x8B5CF6FF
#define COLOR_GRAY 0xAAAAAAFF
#define COLOR_GREEN 0x55DD88FF
#define COLOR_RED 0xFF5555FF

new PlayerMoney[MAX_PLAYERS];
new PlayerLevel[MAX_PLAYERS];
new PlayerExperience[MAX_PLAYERS];

main()
{
    print("========================================");
    print("        VLDST ROLEPLAY");
    print("        VLDST CORE 0.2.0");
    print("        Independent RP Project");
    print("========================================");
}

public OnGameModeInit()
{
    SetGameModeText(VLDST_SERVER_NAME);

    if (!VLDST_DB_Init())
    {
        print("[VLDST] CRITICAL: database unavailable.");
        return 0;
    }

    AddPlayerClass(
        23,
        VLDST_SPAWN_X,
        VLDST_SPAWN_Y,
        VLDST_SPAWN_Z,
        VLDST_SPAWN_A,
        0, 0,
        0, 0,
        0, 0
    );

    ShowPlayerMarkers(PLAYER_MARKERS_MODE_OFF);
    ShowNameTags(1);
    DisableInteriorEnterExits();

    SetWorldTime(12);
    SetWeather(10);

    print("[VLDST] Core 0.2.0 initialized.");
    print("[VLDST] Player system: OK");
    print("[VLDST] Economy system: OK");
    print("[VLDST] Character system: OK");

    return 1;
}

public OnGameModeExit()
{
    VLDST_DB_Close();

    print("[VLDST] Core shutting down.");
    return 1;
}

public OnPlayerConnect(playerid)
{
    PlayerMoney[playerid] = VLDST_START_MONEY;
    PlayerLevel[playerid] = VLDST_START_LEVEL;
    PlayerExperience[playerid] = VLDST_START_EXP;

    VLDST_Account_Reset(playerid);
    VLDST_Character_Reset(playerid);

    VLDST_Account_Check(playerid);

    SendClientMessage(playerid, COLOR_PURPLE,
        "========================================");

    SendClientMessage(playerid, COLOR_WHITE,
        "        Добро пожаловать на VLDST ROLEPLAY!");

    SendClientMessage(playerid, COLOR_GRAY,
        "        VLDST Core 0.2.0");

    SendClientMessage(playerid, COLOR_WHITE,
        "        Система аккаунтов готова к работе.");

    SendClientMessage(playerid, COLOR_PURPLE,
        "========================================");

    return 1;
}

public OnPlayerDisconnect(playerid, reason)
{
    PlayerMoney[playerid] = 0;
    PlayerLevel[playerid] = 0;
    PlayerExperience[playerid] = 0;

    VLDST_Account_Save(playerid);
    VLDST_Account_Logout(playerid);
    VLDST_Character_Reset(playerid);

    return 1;
}

public OnPlayerSpawn(playerid)
{
    VLDST_Character_Spawn(playerid);

    ResetPlayerMoney(playerid);
    GivePlayerMoney(playerid, PlayerMoney[playerid]);

    return 1;
}

public OnPlayerDeath(playerid, killerid, reason)
{
    SendClientMessage(
        playerid,
        COLOR_RED,
        "Вы погибли. Ожидайте возрождения."
    );

    return 1;
}

public OnPlayerText(playerid, text[])
{
    new name[MAX_PLAYER_NAME];
    new message[144];

    GetPlayerName(playerid, name, sizeof(name));

    format(
        message,
        sizeof(message),
        "%s[%d]: %s",
        name,
        playerid,
        text
    );

    SendClientMessageToAll(COLOR_WHITE, message);

    return 0;
}

public OnPlayerCommandText(playerid, cmdtext[])
{
    if (!strcmp(cmdtext, "/help", true))
    {
        SendClientMessage(playerid, COLOR_PURPLE,
            "========== VLDST COMMANDS ==========");

        SendClientMessage(playerid, COLOR_WHITE,
            "/stats - информация о персонаже");

        SendClientMessage(playerid, COLOR_WHITE,
            "/me - действие персонажа");

        SendClientMessage(playerid, COLOR_WHITE,
            "/help - список команд");

        return 1;
    }

    if (!strcmp(cmdtext, "/stats", true))
    {
        new text[144];

        format(
            text,
            sizeof(text),
            "Уровень: %d | Опыт: %d | Деньги: $%d",
            PlayerLevel[playerid],
            PlayerExperience[playerid],
            PlayerMoney[playerid]
        );

        SendClientMessage(playerid, COLOR_GREEN, text);

        return 1;
    }

    if (!strcmp(cmdtext, "/me", true))
    {
        SendClientMessage(
            playerid,
            COLOR_GRAY,
            "Использование: /me [действие]"
        );

        return 1;
    }

    return 0;
}

public OnPlayerUpdate(playerid)
{
    return 1;
}

public OnDialogResponse(playerid, dialogid, response, listitem, inputtext[])
{
    if (dialogid == DIALOG_VLDST_AUTH)
    {
        if (!response)
        {
            Kick(playerid);
            return 1;
        }

        if (listitem == 0)
        {
            VLDST_Account_ShowLogin(playerid);
            return 1;
        }

        if (listitem == 1)
        {
            VLDST_Account_ShowRegister(playerid);
            return 1;
        }

        return 1;
    }

    if (dialogid == DIALOG_VLDST_LOGIN)
    {
        if (!response)
        {
            VLDST_Account_ShowAuth(playerid);
            return 1;
        }

        if (strlen(inputtext) < 4)
        {
            SendClientMessage(
                playerid,
                COLOR_RED,
                "Пароль должен содержать минимум 4 символа."
            );

            VLDST_Account_ShowLogin(playerid);
            return 1;
        }

        VLDST_Account_Login(playerid, inputtext);

        SendClientMessage(
            playerid,
            COLOR_GREEN,
            "Авторизация выполнена. Добро пожаловать!"
        );

        SpawnPlayer(playerid);

        return 1;
    }

    if (dialogid == DIALOG_VLDST_REGISTER)
    {
        if (!response)
        {
            VLDST_Account_ShowAuth(playerid);
            return 1;
        }

        if (strlen(inputtext) < 4)
        {
            SendClientMessage(
                playerid,
                COLOR_RED,
                "Пароль должен содержать минимум 4 символа."
            );

            VLDST_Account_ShowRegister(playerid);
            return 1;
        }

        VLDST_Account_Register(playerid, inputtext);

        SendClientMessage(
            playerid,
            COLOR_GREEN,
            "Аккаунт создан. Добро пожаловать в VLDST ROLEPLAY!"
        );

        SpawnPlayer(playerid);

        return 1;
    }

    return 0;
}
