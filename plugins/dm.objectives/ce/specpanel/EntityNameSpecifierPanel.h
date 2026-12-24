#pragma once

#include "SpecifierPanel.h"
#include "SpecifierPanelFactory.h"
#include <wx/event.h>

class wxPanel;
class wxTextCtrl;

namespace objectives
{

namespace ce
{

/**
 * SpecifierPanel subclass for the SPEC_NAME (name of single entity) specifier
 * type.
 */
class EntityNameSpecifierPanel : 
    public wxEvtHandler,
    public SpecifierPanel
{
protected:
    wxPanel* _panel;
    wxTextCtrl* _entry;

    // The change callback, invoked when the text changes
    std::function<void()> _valueChanged;

    EntityNameSpecifierPanel();

public:
    EntityNameSpecifierPanel(wxWindow* parent);

    virtual ~EntityNameSpecifierPanel();

    /* SpecifierPanel implementation */
    virtual SpecifierPanelPtr create(wxWindow* parent) const override
    {
        return std::make_shared<EntityNameSpecifierPanel>(parent);
    }

    void setChangedCallback(const std::function<void()>& callback) override
    {
        _valueChanged = callback;
    }

    virtual wxWindow* getWidget() override;
    void setValue(const std::string& value) override;
    std::string getValue() const override;

private:
    void onEntryChanged(wxCommandEvent& ev);
    void onBrowseButtonClick(wxCommandEvent& ev);

	// Map registration
	static struct RegHelper
    {
		RegHelper()
        {
			SpecifierPanelFactory::registerType(
				SpecifierType::SPEC_NAME().getName(),
				SpecifierPanelPtr(new EntityNameSpecifierPanel())
			);
		}
	} _regHelper;
};

}

}
