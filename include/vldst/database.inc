#if defined _VLDST_DATABASE_INCLUDED
    #endinput
#endif
#define _VLDST_DATABASE_INCLUDED

#include <a_mysql>

new VLDST_DB;

#define VLDST_DB_HOST "127.0.0.1"
#define VLDST_DB_USER "vldst"
#define VLDST_DB_NAME "vldst"
#define VLDST_DB_PASS "vldst"
#define VLDST_DB_PORT 3306

stock VLDST_DB_Init()
{
    VLDST_DB = mysql_connect(
        VLDST_DB_HOST,
        VLDST_DB_USER,
        VLDST_DB_NAME,
        VLDST_DB_PASS,
        VLDST_DB_PORT
    );

    if (VLDST_DB == 0)
    {
        print("[VLDST][DB] MySQL connection FAILED.");
        return 0;
    }

    print("[VLDST][DB] MySQL connection established.");
    return 1;
}

stock VLDST_DB_Close()
{
    if (VLDST_DB != 0)
    {
        mysql_close(VLDST_DB);
        VLDST_DB = 0;
    }

    return 1;
}
