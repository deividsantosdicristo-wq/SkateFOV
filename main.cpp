#include <mod/amlmod.h>
#include <mod/logger.h>
#include <cstdio>

MYMOD(net.skate.fov, SkateFOV, 1.0, Voce)

#define ARQUIVO "/storage/emulated/0/Android/data/com.rockstargames.gtasa/files/skate_fov.txt"

static float extra = 15.0f;
static int quadros = 0;

static void LerValor()
{
    FILE* f = fopen(ARQUIVO, "r");
    if (!f) return;
    float v;
    if (fscanf(f, "%f", &v) == 1 && v >= -30.0f && v <= 50.0f) extra = v;
    fclose(f);
}

DECL_HOOKv(SetFOV, float fov, bool flag)
{
    if (quadros++ % 60 == 0) LerValor();
    float novo = fov + extra;
    if (novo < 30.0f) novo = 30.0f;
    if (novo > 120.0f) novo = 120.0f;
    SetFOV(novo, flag);
}

ON_MOD_LOAD()
{
    logger->SetTag("SkateFOV");
    void* jogo = aml->GetLibHandle("libGTASA.so");
    uintptr_t f = aml->GetSym(jogo, "_ZN5CDraw6SetFOVEfb");
    if (!f) f = aml->GetSym(jogo, "_ZN5CDraw6SetFOVEf");
    if (!f) { logger->Error("SetFOV nao encontrada"); return; }
    HOOK(SetFOV, f);
    logger->Info("FOV ativo");
}
