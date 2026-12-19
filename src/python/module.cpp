//
// Copyright 2024 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#include <pxr/usdProfiles/pxr.h>
#include <pxr/tf/pyModule.h>

USDPROFILES_NAMESPACE_USING_DIRECTIVE

TF_WRAP_MODULE
{
    // Include non-schema classes here in the format TF_WRAP(CPP_class_name);
    TF_WRAP(UsdProfileRegistry);
    TF_WRAP(UsdProfilesDocUtils);

    // Generated Schema classes.  Do not remove or edit the following line.
    #include "generatedSchema.module.h"
}
