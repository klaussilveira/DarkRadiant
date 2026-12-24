#include "EntityNameSpecifierPanel.h"

#include <wx/button.h>
#include <wx/panel.h>
#include <wx/sizer.h>
#include <wx/textctrl.h>
#include "i18n.h"
#include "wxutil/EntityChooser.h"

namespace objectives
{

namespace ce
{

EntityNameSpecifierPanel::EntityNameSpecifierPanel() :
    _panel(nullptr),
    _entry(nullptr)
{}

EntityNameSpecifierPanel::EntityNameSpecifierPanel(wxWindow* parent) :
    _panel(new wxPanel(parent, wxID_ANY)),
    _entry(new wxTextCtrl(_panel, wxID_ANY))
{
    _entry->Bind(wxEVT_TEXT, &EntityNameSpecifierPanel::onEntryChanged, this);

    auto browseButton = new wxButton(_panel, wxID_ANY, "...", wxDefaultPosition, wxDefaultSize, wxBU_EXACTFIT);
    browseButton->SetToolTip(_("Choose target entity..."));
    browseButton->Bind(wxEVT_BUTTON, &EntityNameSpecifierPanel::onBrowseButtonClick, this);

    _panel->SetSizer(new wxBoxSizer(wxHORIZONTAL));
    _panel->GetSizer()->Add(_entry, 1, wxEXPAND | wxRIGHT, 6);
    _panel->GetSizer()->Add(browseButton, 0, wxEXPAND);
}

EntityNameSpecifierPanel::~EntityNameSpecifierPanel()
{
    delete _panel;
    _panel = nullptr;
}

wxWindow* EntityNameSpecifierPanel::getWidget()
{
    return _panel;
}

void EntityNameSpecifierPanel::setValue(const std::string& value)
{
    _entry->SetValue(value);
}

std::string EntityNameSpecifierPanel::getValue() const
{
    return _entry->GetValue().ToStdString();
}

void EntityNameSpecifierPanel::onEntryChanged(wxCommandEvent& ev)
{
    if (_valueChanged)
    {
        _valueChanged(); // usually points to the abstract ComponentEditor::writeToComponent
    }
}

void EntityNameSpecifierPanel::onBrowseButtonClick(wxCommandEvent& ev)
{
    auto selection = wxutil::EntityChooser::ChooseEntity(getValue(), wxGetTopLevelParent(_panel));

    if (!selection.empty())
    {
        setValue(selection);
    }
}

// Reg helper
EntityNameSpecifierPanel::RegHelper EntityNameSpecifierPanel::_regHelper;

}

}
