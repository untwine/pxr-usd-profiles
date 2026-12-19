//
// Copyright 2026 Pixar
//
// Licensed under the terms set forth in the LICENSE.txt file available at
// https://openusd.org/license.
//
#include <pxr/usdProfiles/pxr.h>

#include <pxr/sdf/data.h>
#include <pxr/sdf/fileFormat.h>

#include <pxr/tf/registryManager.h>
#include <pxr/tf/staticTokens.h>
#include <pxr/tf/type.h>

USDPROFILES_NAMESPACE_OPEN_SCOPE

TF_DEFINE_PRIVATE_TOKENS(
    _Tokens,

    ((Extension, "phony"))
    ((Id, "phony"))
    ((Target, "usd"))
);

class UsdProfilesTestPhonyFileFormat
    : public SdfFileFormat
{
public:
    SDF_FILE_FORMAT_FACTORY_ACCESS;

    bool CanRead(const std::string& file) const override
    { return true; }

    bool Read(
        SdfLayer* layer,
        const std::string& resolvedPath,
        bool metadataOnly) const override
    {
        SdfAbstractDataRefPtr data = InitData(GetDefaultFileFormatArguments());
        _SetLayerData(layer, data);
        return true;
    }

private:
    UsdProfilesTestPhonyFileFormat()
        : SdfFileFormat(_Tokens->Id, TfToken(), _Tokens->Target,
                        _Tokens->Extension)
    {
    }
};

TF_REGISTRY_FUNCTION(TfType)
{
    SDF_DEFINE_FILE_FORMAT(UsdProfilesTestPhonyFileFormat, SdfFileFormat);
}

USDPROFILES_NAMESPACE_CLOSE_SCOPE
