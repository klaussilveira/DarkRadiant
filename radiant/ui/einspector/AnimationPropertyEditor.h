#pragma once

#include "PropertyEditor.h"

namespace ui
{

class AnimationPropertyEditor :
    public PropertyEditor
{
private:
    ITargetKey::Ptr _key;

    void onBrowseButtonClick() override;

public:
    AnimationPropertyEditor(wxWindow* parent, IEntitySelection& entities, const ITargetKey::Ptr& key);

    static Ptr CreateNew(wxWindow* parent, IEntitySelection& entities, const ITargetKey::Ptr& key)
    {
        return std::make_shared<AnimationPropertyEditor>(parent, entities, key);
    }
};

}
