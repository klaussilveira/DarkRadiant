#include "AnimationPropertyEditor.h"
#include "PropertyEditorFactory.h"

#include "i18n.h"
#include "ui/ianimationchooser.h"
#include "ui/idialogmanager.h"

#include <wx/panel.h>

namespace ui
{

AnimationPropertyEditor::AnimationPropertyEditor(wxWindow* parent, IEntitySelection& entities, const ITargetKey::Ptr& key) :
    PropertyEditor(entities),
    _key(key)
{
    constructBrowseButtonPanel(parent, _("Choose animation..."),
        PropertyEditorFactory::getBitmapFor("animation"));
}

void AnimationPropertyEditor::onBrowseButtonClick()
{
    auto* chooser = GlobalDialogManager().createAnimationChooser(wxGetTopLevelParent(getWidget()));

    auto result = chooser->runDialog(getKeyValueFromSelection("model"),
        getKeyValueFromSelection(_key->getFullKey()));

    if (!result.anim.empty())
    {
        setKeyValueOnSelection(_key->getFullKey(), result.anim);
    }

    chooser->destroyDialog();
}

}
