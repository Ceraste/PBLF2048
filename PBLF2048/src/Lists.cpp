#include "head.h"

const char* getStoragePath()
{
    static char storagePath[MAX_PATH] = { 0 };
    static bool initialized = false;
    char moduleDirectory[MAX_PATH] = { 0 };

    if (initialized)
    {
        return storagePath;
    }

    DWORD length = GetModuleFileNameA(NULL, moduleDirectory, MAX_PATH);
    if (length == 0 || length >= MAX_PATH)
    {
        strcpy_s(storagePath, MAX_PATH, STORAGE_RELATIVE_PATH);
        initialized = true;
        return storagePath;
    }

    for (int i = (int)length - 1; i >= 0; i--)
    {
        if (moduleDirectory[i] == '\\' || moduleDirectory[i] == '/')
        {
            moduleDirectory[i + 1] = '\0';
            break;
        }
    }

    strcpy_s(storagePath, MAX_PATH, moduleDirectory);
    strcat_s(storagePath, MAX_PATH, STORAGE_RELATIVE_PATH);

    for (char* cursor = storagePath; *cursor != '\0'; cursor++)
    {
        if (*cursor != '\\' && *cursor != '/')
        {
            continue;
        }

        char saved = *(cursor + 1);
        *(cursor + 1) = '\0';
        CreateDirectoryA(storagePath, NULL);
        *(cursor + 1) = saved;
    }

    initialized = true;
    return storagePath;
}

void delete_list(GameList** ptr)
{
    GameList* temp = *ptr;
    while (temp != NULL)
    {
        GameList* next = temp->next;
        free(temp);
        temp = next;
    }
    *ptr = NULL;
}

void delete_list_and_file(GameList** dptr)
{
    delete_list(dptr);
    remove(getStoragePath());
}

GameList* init_list()
{
    GameList* head = NULL;
    GameList* tail = NULL;
    const char* path = getStoragePath();

    FILE* fpCheck = fopen(path, "r");
    if (fpCheck == NULL)
    {
        FILE* fpCreate = fopen(path, "w");
        if (fpCreate != NULL)
        {
            fclose(fpCreate);
        }
    }
    else
    {
        fclose(fpCheck);
    }

    FILE* fp = fopen(path, "r");
    if (fp == NULL)
    {
        return NULL;
    }

    while (1)
    {
        int id = 0;
        int scoreValue = 0;
        int step = 0;

        if (fscanf(fp, "%d %d %d", &id, &scoreValue, &step) != 3)
        {
            break;
        }

        if (scoreValue > highScore)
        {
            highScore = scoreValue;
        }
        if (id >= gameId)
        {
            gameId = id + 1;
        }

        GameList* newNode = (GameList*)malloc(sizeof(GameList));
        if (newNode == NULL)
        {
            fclose(fp);
            delete_list(&head);
            return NULL;
        }

        newNode->data.id = id;
        newNode->data.score = scoreValue;
        newNode->data.step = step;
        newNode->next = NULL;

        if (head == NULL)
        {
            head = newNode;
            tail = newNode;
        }
        else
        {
            tail->next = newNode;
            tail = newNode;
        }
    }

    fclose(fp);
    return head;
}

bool save_to_file(GameList* list)
{
    if (list == NULL)
    {
        return true;
    }

    FILE* fp = fopen(getStoragePath(), "w");
    if (fp == NULL)
    {
        return false;
    }

    GameList* temp = list;
    while (temp != NULL)
    {
        fprintf(fp, "%d %d %d\n", temp->data.id, temp->data.score, temp->data.step);
        temp = temp->next;
    }

    fclose(fp);
    return true;
}

void output_list(GameList* list)
{
    GameList* temp = list;
    while (temp != NULL)
    {
        printf("ID:%d SCORE:%d STEPS:%d\n", temp->data.id, temp->data.score, temp->data.step);
        temp = temp->next;
    }
}

bool add_to_list(GameList** list, GameInfo gameinfo)
{
    GameList* newNode = (GameList*)malloc(sizeof(GameList));
    if (newNode == NULL)
    {
        return false;
    }

    newNode->data = gameinfo;
    newNode->next = NULL;

    if (*list == NULL)
    {
        *list = newNode;
        return true;
    }

    GameList* temp = *list;
    while (temp->next != NULL)
    {
        temp = temp->next;
    }
    temp->next = newNode;
    return true;
}

void saveCurrentGameRecord()
{
    GameInfo newRecord = transformer(gameId++, score, moveCount);
    if (add_to_list(&gameRecords, newRecord))
    {
        save_to_file(gameRecords);
    }
}

GameInfo transformer(int id, int scoreValue, int step)
{
    GameInfo gameinfo;
    gameinfo.id = id;
    gameinfo.score = scoreValue;
    gameinfo.step = step;
    return gameinfo;
}
