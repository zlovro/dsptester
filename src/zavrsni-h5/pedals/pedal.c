//
// Created by lovro on 19/06/2026.
// Copyright (c) 2026 lovro. All rights reserved.
//

#include "pedal.h"

#include <wchar.h>

#include "pedal_compressor.h"
#include "pedal_distorsion.h"
#include "pedal_eq.h"
#include "pedal_noisegate.h"
#include "pedal_volume.h"
#include "../screens/pedalboard.h"

f32 Pedal_LastSample = 0;

#define PEDAL_REGISTER_BLUEPRINT_EX(t, id, abbrev, n) Pedal_Blueprint t ## Blueprint = PEDAL_BLUEPRINT(t, id, abbrev, n); t t ## Instances[n] = {}
#define PEDAL_REGISTER_BLUEPRINT(t, id, abbrev) PEDAL_REGISTER_BLUEPRINT_EX(t, id, abbrev, PEDALBOARD_PEDAL_COUNT)

#define PEDAL_REGISTER(t, id) [id] = (Pedal_RegistryEntry){&t ## Blueprint, t ## Instances}

PEDAL_REGISTER_BLUEPRINT(Pedal_Distorsion, PEDAL_ID_DISTORSION, "DS");
PEDAL_REGISTER_BLUEPRINT(Pedal_Eq, PEDAL_ID_EQ, "EQ");
PEDAL_REGISTER_BLUEPRINT(Pedal_Volume, PEDAL_ID_VOLUME, "VOL");
PEDAL_REGISTER_BLUEPRINT(Pedal_Compressor, PEDAL_ID_COMPRESSOR, "CMP");

PEDAL_REGISTER_BLUEPRINT_EX(Pedal_NoiseGate, PEDAL_ID_NOISEGATE, "GAT", 1);

Pedal_RegistryEntry Pedal_Registry[] = {
    PEDAL_REGISTER(Pedal_Compressor, PEDAL_ID_COMPRESSOR),
    PEDAL_REGISTER(Pedal_Distorsion, PEDAL_ID_DISTORSION),
    PEDAL_REGISTER(Pedal_Eq, PEDAL_ID_EQ),
    PEDAL_REGISTER(Pedal_NoiseGate, PEDAL_ID_NOISEGATE),
    PEDAL_REGISTER(Pedal_Volume, PEDAL_ID_VOLUME),
};

bool Pedal_RegistryDone = false;

void Pedal_RegisterPedals()
{
    for (int i = 0; i < PEDAL_COUNT; ++i)
    {
        Pedal_RegistryEntry registryEntry = Pedal_Registry[i];

        Pedal_Blueprint *blueprint = registryEntry.blueprint;
        PedalId          id        = blueprint->id;

        void *instance = registryEntry.instances;
        for (int j = 0; j < blueprint->maxInstances; ++j)
        {
            // pedal common data must always be at offset 0x0
            Pedal_CommonData *common = instance;

            common->id          = id;
            common->selectedIdx = 0;

            blueprint->funcInit(instance);

            instance += blueprint->instanceSize;
        }
    }

    Pedal_RegistryDone = true;
}
