#pragma once
#include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/listctrl.h>
#include <wx/dcbuffer.h>
#include <cstdlib>
#include "../core/BloodBankManager.h"
#include "../core/FileStorage.h"
#include "MapPanel.h"

// Custom brand header banner with non-overlapping logo, title, subtitle & pill badge
class HeaderPanel : public wxPanel {
public:
    HeaderPanel(wxWindow* parent, wxWindowID id = wxID_ANY)
        : wxPanel(parent, id, wxDefaultPosition, wxSize(-1, 78)) {
        SetBackgroundStyle(wxBG_STYLE_PAINT);
        Bind(wxEVT_PAINT, &HeaderPanel::OnPaint, this);
    }

private:
    void OnPaint(wxPaintEvent&) {
        wxAutoBufferedPaintDC dc(this);
        wxRect rect = GetClientRect();
        dc.GradientFillLinear(rect, wxColour(255, 255, 255), wxColour(245, 248, 252), wxBOTTOM);

        // 1. Custom BloodBridge Logo (centered vertically, generous margin on right)
        int lx = 22, ly = 39;

        // Blood Droplet (Crimson)
        dc.SetPen(wxPen(wxColour(165, 15, 30), 1));
        dc.SetBrush(wxBrush(wxColour(190, 20, 38)));
        wxPoint drop[4];
        drop[0] = wxPoint(lx + 18, ly - 22);
        drop[1] = wxPoint(lx + 34, ly + 8);
        drop[2] = wxPoint(lx + 18, ly + 22);
        drop[3] = wxPoint(lx + 2,  ly + 8);
        dc.DrawPolygon(4, drop);

        // Bridge Arch & Deck
        dc.SetPen(wxPen(*wxWHITE, 3));
        dc.SetBrush(*wxTRANSPARENT_BRUSH);
        dc.DrawArc(lx + 3, ly + 8, lx + 33, ly + 8, lx + 18, ly - 4);

        dc.SetPen(wxPen(wxColour(26, 43, 76), 2));
        dc.DrawLine(lx, ly + 8, lx + 36, ly + 8);
        dc.DrawLine(lx + 7, ly + 8, lx + 7, ly + 15);
        dc.DrawLine(lx + 18, ly + 8, lx + 18, ly + 16);
        dc.DrawLine(lx + 29, ly + 8, lx + 29, ly + 15);

        // 2. Title Typography (dynamically positioned via GetTextExtent — zero overlap)
        int textX = lx + 52;
        wxFont titleFont(22, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
        dc.SetFont(titleFont);

        wxString part1 = "Blood";
        wxString part2 = "Bridge";
        wxSize p1Size = dc.GetTextExtent(part1);
        wxSize p2Size = dc.GetTextExtent(part2);

        dc.SetTextForeground(wxColour(185, 18, 36));
        dc.DrawText(part1, textX, ly - 24);
        dc.SetTextForeground(wxColour(26, 43, 76));
        dc.DrawText(part2, textX + p1Size.x, ly - 24);

        // Subtitle cleanly underneath
        wxFont subFont(8, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL);
        dc.SetFont(subFont);
        dc.SetTextForeground(wxColour(95, 105, 120));
        dc.DrawText("COLD-CHAIN & EMERGENCY BLOOD BANK MANAGER", textX + 1, ly + 10);

        // 3. Online Status Badge (dynamically sized around text so nothing overflows)
        wxFont badgeFont(9, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD);
        dc.SetFont(badgeFont);
        wxString badgeText = "System: Online";
        wxSize bsz = dc.GetTextExtent(badgeText);

        int badgeW = bsz.x + 36;
        int badgeH = bsz.y + 12;
        int badgeX = textX + p1Size.x + p2Size.x + 28;
        if (badgeX < textX + 275) badgeX = textX + 275; // keep clear of subtitle
        int badgeY = ly - badgeH / 2 - 4;

        dc.SetBrush(wxBrush(wxColour(222, 246, 228)));
        dc.SetPen(wxPen(wxColour(125, 205, 145), 1));
        dc.DrawRoundedRectangle(badgeX, badgeY, badgeW, badgeH, badgeH / 2);

        dc.SetBrush(wxBrush(wxColour(35, 175, 70)));
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.DrawCircle(badgeX + 13, badgeY + badgeH / 2, 4);

        dc.SetTextForeground(wxColour(25, 115, 48));
        dc.DrawText(badgeText, badgeX + 24, badgeY + 6);

        // Bottom divider
        dc.SetPen(wxPen(wxColour(220, 226, 236), 1));
        dc.DrawLine(0, rect.height - 1, rect.width, rect.height - 1);
    }
};

class MainFrame : public wxFrame {
private:
    BloodBankManager manager;
    wxNotebook* notebook = nullptr;

    // Color palette for explicit light-card contrast (fixes GTK dark-theme white text)
    const wxColour kPanelBg   = wxColour(248, 250, 253);
    const wxColour kTextDark  = wxColour(30, 36, 48);
    const wxColour kTextMuted = wxColour(75, 85, 100);
    const wxColour kNavy      = wxColour(26, 43, 76);
    const wxColour kCrimson   = wxColour(185, 18, 36);

    // Donors tab
    wxTextCtrl *dId, *dName, *dPhone, *dCity, *dDate, *dNode;
    wxChoice* dGroup;
    wxListCtrl* donorList;

    // Hospitals tab
    wxTextCtrl *hId, *hName, *hPhone, *hCity, *hNode;
    wxListCtrl* hospList;

    // Inventory & Requests tab
    wxTextCtrl *uId, *uDonorId, *uHospId, *uExpiry;
    wxChoice* uGroup;
    wxStaticText* lastDispatchedLbl;

    wxTextCtrl *rId, *rHospId, *rQty, *rTime;
    wxChoice *rUrgency, *rGroup;
    wxStaticText* lastProcessedLbl;

    // Live Map tab
    MapPanel* mapPanel = nullptr;
    wxChoice *accNodeChoice, *routeStartChoice, *routeEndChoice;
    wxStaticText* mapStatusLbl;

    int nextAutoReqId = 900;

public:
    MainFrame()
        : wxFrame(nullptr, wxID_ANY, "BloodBridge — Blood Bank & Cold-Chain Manager",
                  wxDefaultPosition, wxSize(1060, 740)),
          manager(10) {
        system("mkdir -p data");
        seedCityGraph();

        auto* root = new wxBoxSizer(wxVERTICAL);
        SetBackgroundColour(wxColour(242, 245, 250));

        // Top Brand Header Banner + Save/Load buttons
        auto* brandHeader = new HeaderPanel(this);

        auto* btnSave = new wxButton(this, wxID_ANY, "Save Data", wxDefaultPosition, wxSize(104, 34));
        auto* btnLoad = new wxButton(this, wxID_ANY, "Load Data", wxDefaultPosition, wxSize(104, 34));
        btnSave->SetBackgroundColour(wxColour(26, 85, 160));
        btnSave->SetForegroundColour(*wxWHITE);
        btnLoad->SetBackgroundColour(wxColour(23, 152, 174));
        btnLoad->SetForegroundColour(*wxWHITE);

        auto* rightBtns = new wxBoxSizer(wxHORIZONTAL);
        rightBtns->Add(btnSave, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 10);
        rightBtns->Add(btnLoad, 0, wxALIGN_CENTER_VERTICAL | wxRIGHT, 16);

        auto* bannerFull = new wxBoxSizer(wxHORIZONTAL);
        bannerFull->Add(brandHeader, 1, wxEXPAND);
        bannerFull->Add(rightBtns, 0, wxALIGN_CENTER_VERTICAL);
        root->Add(bannerFull, 0, wxEXPAND);

        // Tabbed Notebook
        notebook = new wxNotebook(this, wxID_ANY);
        notebook->AddPage(buildDonorsTab(notebook), " Donors ", true);
        notebook->AddPage(buildHospitalsTab(notebook), " Hospitals ");
        notebook->AddPage(buildInventoryTab(notebook), " Inventory & Requests ");
        notebook->AddPage(buildLiveMapTab(notebook), " Live City Map ");
        root->Add(notebook, 1, wxEXPAND | wxALL, 12);

        SetSizer(root);
        CreateStatusBar();

        btnSave->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            if (FileStorage::saveAll(manager))
                SetStatusText("Saved all 4 CSV files to data/");
            else
                SetStatusText("Error saving CSV files.");
        });
        btnLoad->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            if (FileStorage::loadAll(manager)) {
                refreshTables();
                SetStatusText("Loaded data from data/*.csv");
            } else {
                SetStatusText("No saved CSV files found (or load error).");
            }
        });

        if (!FileStorage::loadAll(manager)) {
            seedSampleRecords();
        }
        refreshTables();
        SetStatusText("Ready — Zero-STL backend loaded with 10-node city network.");
        Centre();
    }

private:
    wxStaticText* makeLabel(wxWindow* parent, const wxString& text) {
        auto* lbl = new wxStaticText(parent, wxID_ANY, text);
        lbl->SetForegroundColour(kTextDark);
        return lbl;
    }

    wxTextCtrl* makeInput(wxWindow* parent, const wxString& val = "") {
        auto* tc = new wxTextCtrl(parent, wxID_ANY, val);
        tc->SetBackgroundColour(*wxWHITE);
        tc->SetForegroundColour(kTextDark);
        return tc;
    }

    void styleListCtrl(wxListCtrl* list) {
        list->SetBackgroundColour(*wxWHITE);
        list->SetForegroundColour(kTextDark);
    }

    void seedCityGraph() {
        manager.addRoad(0, 1, 3.2); manager.addRoad(0, 2, 2.0); manager.addRoad(0, 3, 3.5);
        manager.addRoad(1, 4, 2.8); manager.addRoad(1, 2, 2.2); manager.addRoad(2, 5, 2.5);
        manager.addRoad(2, 3, 2.1); manager.addRoad(3, 6, 3.0); manager.addRoad(4, 5, 2.4);
        manager.addRoad(4, 7, 2.9); manager.addRoad(5, 6, 2.6); manager.addRoad(5, 8, 3.1);
        manager.addRoad(6, 9, 2.7); manager.addRoad(7, 8, 2.3); manager.addRoad(8, 9, 2.2);
    }

    void seedSampleRecords() {
        manager.addDonor(Donor(101, "Ali Khan", "O+", "0300-1111111", "Lahore", "2026-09-10", 1));
        manager.addDonor(Donor(102, "Sara Ahmed", "A-", "0300-2222222", "Okara", "2026-09-20", 3));
        manager.addDonor(Donor(103, "Hamza Raza", "B+", "0300-3333333", "KSK", "2026-10-05", 7));

        manager.addHospital(Hospital(201, "Mayo Hospital", "042-1111111", "Lahore", 4));
        manager.addHospital(Hospital(202, "DHQ Hospital", "044-2222222", "Okara", 8));
        manager.addHospital(Hospital(203, "Jinnah Hospital", "042-3333333", "Lahore", 9));

        manager.addBloodUnit(BloodUnit(501, 101, 201, "O+", "2027-01-15"));
        manager.addBloodUnit(BloodUnit(502, 102, 202, "A-", "2027-02-20"));
        manager.addBloodUnit(BloodUnit(503, 103, 203, "B+", "2027-03-01"));
    }

    wxArrayString bloodGroups() {
        wxArrayString arr;
        arr.Add("O+"); arr.Add("O-"); arr.Add("A+"); arr.Add("A-");
        arr.Add("B+"); arr.Add("B-"); arr.Add("AB+"); arr.Add("AB-");
        return arr;
    }

    wxArrayString nodeLabels() {
        wxArrayString arr;
        for (int i = 0; i < 10; i++) arr.Add(wxString::Format("N%d", i));
        return arr;
    }

    // ==================== TAB 1: DONORS ====================
    wxPanel* buildDonorsTab(wxWindow* parent) {
        auto* panel = new wxPanel(parent);
        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);
        auto* sizer = new wxBoxSizer(wxHORIZONTAL);

        auto* formBox = new wxStaticBoxSizer(wxVERTICAL, panel, "Register / Find Donor");
        formBox->GetStaticBox()->SetForegroundColour(kNavy);
        auto* grid = new wxFlexGridSizer(2, 8, 10);
        grid->AddGrowableCol(1, 1);

        dId    = makeInput(panel);
        dName  = makeInput(panel);
        dGroup = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, bloodGroups());
        dGroup->SetSelection(0);
        dGroup->SetBackgroundColour(*wxWHITE);
        dGroup->SetForegroundColour(kTextDark);
        dPhone = makeInput(panel);
        dCity  = makeInput(panel);
        dDate  = makeInput(panel, "2026-12-31");
        dNode  = makeInput(panel, "1");

        grid->Add(makeLabel(panel, "Donor ID:"),    0, wxALIGN_CENTER_VERTICAL); grid->Add(dId, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Full Name:"),   0, wxALIGN_CENTER_VERTICAL); grid->Add(dName, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Blood Group:"), 0, wxALIGN_CENTER_VERTICAL); grid->Add(dGroup, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Phone:"),       0, wxALIGN_CENTER_VERTICAL); grid->Add(dPhone, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "City:"),        0, wxALIGN_CENTER_VERTICAL); grid->Add(dCity, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Last Donate:"), 0, wxALIGN_CENTER_VERTICAL); grid->Add(dDate, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Node Index:"),  0, wxALIGN_CENTER_VERTICAL); grid->Add(dNode, 1, wxEXPAND);

        formBox->Add(grid, 0, wxEXPAND | wxALL, 12);
        auto* btns = new wxBoxSizer(wxHORIZONTAL);
        auto* btnAdd = new wxButton(panel, wxID_ANY, "Add Donor");
        auto* btnFind = new wxButton(panel, wxID_ANY, "Find by ID");
        btnAdd->SetBackgroundColour(kCrimson); btnAdd->SetForegroundColour(*wxWHITE);
        btnFind->SetBackgroundColour(kNavy);   btnFind->SetForegroundColour(*wxWHITE);
        btns->Add(btnAdd, 1, wxRIGHT, 8);
        btns->Add(btnFind, 1);
        formBox->Add(btns, 0, wxEXPAND | wxALL, 10);

        donorList = new wxListCtrl(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxBORDER_SUNKEN);
        styleListCtrl(donorList);
        donorList->InsertColumn(0, "ID", wxLIST_FORMAT_LEFT, 70);
        donorList->InsertColumn(1, "Name", wxLIST_FORMAT_LEFT, 170);
        donorList->InsertColumn(2, "Group", wxLIST_FORMAT_LEFT, 75);
        donorList->InsertColumn(3, "City", wxLIST_FORMAT_LEFT, 130);
        donorList->InsertColumn(4, "Node", wxLIST_FORMAT_LEFT, 70);

        sizer->Add(formBox, 0, wxEXPAND | wxALL, 12);
        sizer->Add(donorList, 1, wxEXPAND | wxALL, 12);
        panel->SetSizer(sizer);

        btnAdd->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            long id = 0, node = 0;
            dId->GetValue().ToLong(&id);
            dNode->GetValue().ToLong(&node);
            Donor d(id,
                    CustomString(dName->GetValue().mb_str()),
                    CustomString(dGroup->GetStringSelection().mb_str()),
                    CustomString(dPhone->GetValue().mb_str()),
                    CustomString(dCity->GetValue().mb_str()),
                    CustomString(dDate->GetValue().mb_str()),
                    node);
            manager.addDonor(d);
            refreshTables();
            SetStatusText(wxString::Format("Donor #%ld added to HashTable.", id));
        });

        btnFind->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            long id = 0;
            dId->GetValue().ToLong(&id);
            Donor* d = manager.findDonor(id);
            if (d) {
                dName->SetValue(d->getName().c_str());
                dPhone->SetValue(d->getPhone().c_str());
                dCity->SetValue(d->getCity().c_str());
                dDate->SetValue(d->getLastDonationDate().c_str());
                dNode->SetValue(wxString::Format("%d", d->getNodeIndex()));
                SetStatusText(wxString::Format("Found Donor #%ld (%s) via O(1) HashTable lookup.", id, d->getName().c_str()));
            } else {
                SetStatusText(wxString::Format("Donor #%ld not found.", id));
            }
        });
        return panel;
    }

    // ==================== TAB 2: HOSPITALS ====================
    wxPanel* buildHospitalsTab(wxWindow* parent) {
        auto* panel = new wxPanel(parent);
        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);
        auto* sizer = new wxBoxSizer(wxHORIZONTAL);

        auto* formBox = new wxStaticBoxSizer(wxVERTICAL, panel, "Register / Find Hospital");
        formBox->GetStaticBox()->SetForegroundColour(kNavy);
        auto* grid = new wxFlexGridSizer(2, 8, 10);
        grid->AddGrowableCol(1, 1);

        hId    = makeInput(panel);
        hName  = makeInput(panel);
        hPhone = makeInput(panel);
        hCity  = makeInput(panel);
        hNode  = makeInput(panel, "4");

        grid->Add(makeLabel(panel, "Hospital ID:"), 0, wxALIGN_CENTER_VERTICAL); grid->Add(hId, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Name:"),        0, wxALIGN_CENTER_VERTICAL); grid->Add(hName, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Phone:"),       0, wxALIGN_CENTER_VERTICAL); grid->Add(hPhone, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "City:"),        0, wxALIGN_CENTER_VERTICAL); grid->Add(hCity, 1, wxEXPAND);
        grid->Add(makeLabel(panel, "Node Index:"),  0, wxALIGN_CENTER_VERTICAL); grid->Add(hNode, 1, wxEXPAND);

        formBox->Add(grid, 0, wxEXPAND | wxALL, 12);
        auto* btns = new wxBoxSizer(wxHORIZONTAL);
        auto* btnAdd = new wxButton(panel, wxID_ANY, "Add Hospital");
        auto* btnFind = new wxButton(panel, wxID_ANY, "Find by ID");
        btnAdd->SetBackgroundColour(kCrimson); btnAdd->SetForegroundColour(*wxWHITE);
        btnFind->SetBackgroundColour(kNavy);   btnFind->SetForegroundColour(*wxWHITE);
        btns->Add(btnAdd, 1, wxRIGHT, 8);
        btns->Add(btnFind, 1);
        formBox->Add(btns, 0, wxEXPAND | wxALL, 10);

        hospList = new wxListCtrl(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxLC_REPORT | wxBORDER_SUNKEN);
        styleListCtrl(hospList);
        hospList->InsertColumn(0, "ID", wxLIST_FORMAT_LEFT, 70);
        hospList->InsertColumn(1, "Name", wxLIST_FORMAT_LEFT, 200);
        hospList->InsertColumn(2, "City", wxLIST_FORMAT_LEFT, 130);
        hospList->InsertColumn(3, "Node", wxLIST_FORMAT_LEFT, 70);

        sizer->Add(formBox, 0, wxEXPAND | wxALL, 12);
        sizer->Add(hospList, 1, wxEXPAND | wxALL, 12);
        panel->SetSizer(sizer);

        btnAdd->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            long id = 0, node = 0;
            hId->GetValue().ToLong(&id);
            hNode->GetValue().ToLong(&node);
            Hospital h(id,
                       CustomString(hName->GetValue().mb_str()),
                       CustomString(hPhone->GetValue().mb_str()),
                       CustomString(hCity->GetValue().mb_str()),
                       node);
            manager.addHospital(h);
            refreshTables();
            SetStatusText(wxString::Format("Hospital #%ld added.", id));
        });

        btnFind->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            long id = 0;
            hId->GetValue().ToLong(&id);
            Hospital* h = manager.findHospital(id);
            if (h) {
                hName->SetValue(h->getName().c_str());
                hPhone->SetValue(h->getPhone().c_str());
                hCity->SetValue(h->getCity().c_str());
                hNode->SetValue(wxString::Format("%d", h->getNodeIndex()));
                SetStatusText(wxString::Format("Found Hospital #%ld (%s).", id, h->getName().c_str()));
            } else {
                SetStatusText(wxString::Format("Hospital #%ld not found.", id));
            }
        });
        return panel;
    }

    // ==================== TAB 3: INVENTORY & REQUESTS ====================
    wxPanel* buildInventoryTab(wxWindow* parent) {
        auto* panel = new wxPanel(parent);
        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);
        auto* sizer = new wxBoxSizer(wxHORIZONTAL);

        auto* invBox = new wxStaticBoxSizer(wxVERTICAL, panel, "Blood Inventory (FEFO MinHeap)");
        invBox->GetStaticBox()->SetForegroundColour(kNavy);
        auto* ig = new wxFlexGridSizer(2, 8, 10);
        ig->AddGrowableCol(1, 1);

        uId      = makeInput(panel);
        uDonorId = makeInput(panel, "101");
        uHospId  = makeInput(panel, "201");
        uGroup   = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, bloodGroups());
        uGroup->SetSelection(0);
        uGroup->SetBackgroundColour(*wxWHITE);
        uGroup->SetForegroundColour(kTextDark);
        uExpiry  = makeInput(panel, "2027-01-30");

        ig->Add(makeLabel(panel, "Unit ID:"),     0, wxALIGN_CENTER_VERTICAL); ig->Add(uId, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Donor ID:"),    0, wxALIGN_CENTER_VERTICAL); ig->Add(uDonorId, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Hospital ID:"), 0, wxALIGN_CENTER_VERTICAL); ig->Add(uHospId, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Blood Group:"), 0, wxALIGN_CENTER_VERTICAL); ig->Add(uGroup, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Expiry Date:"), 0, wxALIGN_CENTER_VERTICAL); ig->Add(uExpiry, 1, wxEXPAND);
        invBox->Add(ig, 0, wxEXPAND | wxALL, 12);

        auto* btnAddUnit = new wxButton(panel, wxID_ANY, "Add Blood Unit");
        auto* btnDispatch = new wxButton(panel, wxID_ANY, "Dispatch Next Expiring Unit");
        btnAddUnit->SetBackgroundColour(kCrimson); btnAddUnit->SetForegroundColour(*wxWHITE);
        btnDispatch->SetBackgroundColour(kNavy);   btnDispatch->SetForegroundColour(*wxWHITE);
        lastDispatchedLbl = new wxStaticText(panel, wxID_ANY, "Last Dispatched: (none)");
        lastDispatchedLbl->SetForegroundColour(kTextMuted);

        invBox->Add(btnAddUnit, 0, wxEXPAND | wxALL, 6);
        invBox->Add(btnDispatch, 0, wxEXPAND | wxALL, 6);
        invBox->Add(lastDispatchedLbl, 0, wxALL, 10);

        auto* reqBox = new wxStaticBoxSizer(wxVERTICAL, panel, "Hospital Requests (Priority MinHeap)");
        reqBox->GetStaticBox()->SetForegroundColour(kNavy);
        auto* rg = new wxFlexGridSizer(2, 8, 10);
        rg->AddGrowableCol(1, 1);

        rId     = makeInput(panel);
        rHospId = makeInput(panel, "201");
        rQty    = makeInput(panel, "1");
        wxArrayString urg; urg.Add("1 - Critical"); urg.Add("2 - Urgent"); urg.Add("3 - Normal");
        rUrgency = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, urg);
        rUrgency->SetSelection(0);
        rUrgency->SetBackgroundColour(*wxWHITE);
        rUrgency->SetForegroundColour(kTextDark);
        rGroup   = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, bloodGroups());
        rGroup->SetSelection(0);
        rGroup->SetBackgroundColour(*wxWHITE);
        rGroup->SetForegroundColour(kTextDark);
        rTime    = makeInput(panel, "2026-12-31 01:45");

        rg->Add(makeLabel(panel, "Request ID:"),  0, wxALIGN_CENTER_VERTICAL); rg->Add(rId, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Hospital ID:"), 0, wxALIGN_CENTER_VERTICAL); rg->Add(rHospId, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Quantity:"),    0, wxALIGN_CENTER_VERTICAL); rg->Add(rQty, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Urgency:"),     0, wxALIGN_CENTER_VERTICAL); rg->Add(rUrgency, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Blood Group:"), 0, wxALIGN_CENTER_VERTICAL); rg->Add(rGroup, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Timestamp:"),   0, wxALIGN_CENTER_VERTICAL); rg->Add(rTime, 1, wxEXPAND);
        reqBox->Add(rg, 0, wxEXPAND | wxALL, 12);

        auto* btnAddReq = new wxButton(panel, wxID_ANY, "Submit Blood Request");
        auto* btnProcess = new wxButton(panel, wxID_ANY, "Process Next Urgent Request");
        btnAddReq->SetBackgroundColour(kCrimson); btnAddReq->SetForegroundColour(*wxWHITE);
        btnProcess->SetBackgroundColour(kNavy);   btnProcess->SetForegroundColour(*wxWHITE);
        lastProcessedLbl = new wxStaticText(panel, wxID_ANY, "Last Processed: (none)");
        lastProcessedLbl->SetForegroundColour(kTextMuted);

        reqBox->Add(btnAddReq, 0, wxEXPAND | wxALL, 6);
        reqBox->Add(btnProcess, 0, wxEXPAND | wxALL, 6);
        reqBox->Add(lastProcessedLbl, 0, wxALL, 10);

        sizer->Add(invBox, 1, wxEXPAND | wxALL, 12);
        sizer->Add(reqBox, 1, wxEXPAND | wxALL, 12);
        panel->SetSizer(sizer);

        btnAddUnit->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            long id = 0, did = 0, hid = 0;
            uId->GetValue().ToLong(&id);
            uDonorId->GetValue().ToLong(&did);
            uHospId->GetValue().ToLong(&hid);
            BloodUnit u(id, did, hid,
                        CustomString(uGroup->GetStringSelection().mb_str()),
                        CustomString(uExpiry->GetValue().mb_str()));
            manager.addBloodUnit(u);
            SetStatusText(wxString::Format("Blood Unit #%ld pushed to MinHeap.", id));
        });

        btnDispatch->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            if (!manager.hasInventory()) {
                lastDispatchedLbl->SetLabel("Last Dispatched: Inventory empty.");
                return;
            }
            BloodUnit u = manager.getNextExpiringUnit();
            lastDispatchedLbl->SetLabel(wxString::Format(
                "Last Dispatched: Unit #%d | %s | Exp: %s",
                u.getUnitId(), u.getBloodGroup().c_str(), u.getExpiryDate().c_str()));
            SetStatusText("Dispatched soonest-to-expire blood unit from MinHeap.");
        });

        btnAddReq->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            long id = 0, hid = 0, qty = 1;
            rId->GetValue().ToLong(&id);
            rHospId->GetValue().ToLong(&hid);
            rQty->GetValue().ToLong(&qty);
            int urgLvl = rUrgency->GetSelection() + 1;
            BloodRequest r(id, hid, qty, urgLvl,
                           CustomString(rGroup->GetStringSelection().mb_str()),
                           CustomString(rTime->GetValue().mb_str()));
            manager.addBloodRequest(r);
            SetStatusText(wxString::Format("Request #%ld pushed to Priority MinHeap.", id));
        });

        btnProcess->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            if (!manager.hasPendingRequests()) {
                lastProcessedLbl->SetLabel("Last Processed: No pending requests.");
                return;
            }
            BloodRequest r = manager.processNextRequest();
            lastProcessedLbl->SetLabel(wxString::Format(
                "Last Processed: Req #%d | Urg: %d | %s",
                r.getRequestId(), r.getUrgency(), r.getTimestamp().c_str()));
            SetStatusText("Processed highest-priority blood request.");
        });

        return panel;
    }

    // ==================== TAB 4: LIVE CITY MAP ====================
    wxPanel* buildLiveMapTab(wxWindow* parent) {
        auto* panel = new wxPanel(parent);
        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);
        auto* sizer = new wxBoxSizer(wxHORIZONTAL);

        mapPanel = new MapPanel(panel);

        auto* ctrlBox = new wxStaticBoxSizer(wxVERTICAL, panel, "Live Dispatch Controls");
        ctrlBox->GetStaticBox()->SetForegroundColour(kNavy);

        ctrlBox->Add(makeLabel(panel, "Accident Location:"), 0, wxTOP | wxLEFT | wxRIGHT, 6);
        accNodeChoice = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, nodeLabels());
        accNodeChoice->SetSelection(5);
        accNodeChoice->SetBackgroundColour(*wxWHITE);
        accNodeChoice->SetForegroundColour(kTextDark);
        ctrlBox->Add(accNodeChoice, 0, wxEXPAND | wxALL, 6);

        auto* btnAccident = new wxButton(panel, wxID_ANY, "Trigger Accident & Dispatch");
        btnAccident->SetBackgroundColour(kCrimson);
        btnAccident->SetForegroundColour(*wxWHITE);
        ctrlBox->Add(btnAccident, 0, wxEXPAND | wxALL, 6);

        ctrlBox->AddSpacer(14);
        ctrlBox->Add(makeLabel(panel, "Custom Route (Dijkstra):"), 0, wxLEFT | wxRIGHT, 6);
        routeStartChoice = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, nodeLabels());
        routeEndChoice = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, nodeLabels());
        routeStartChoice->SetSelection(0);
        routeEndChoice->SetSelection(8);
        routeStartChoice->SetBackgroundColour(*wxWHITE);
        routeStartChoice->SetForegroundColour(kTextDark);
        routeEndChoice->SetBackgroundColour(*wxWHITE);
        routeEndChoice->SetForegroundColour(kTextDark);
        ctrlBox->Add(routeStartChoice, 0, wxEXPAND | wxALL, 4);
        ctrlBox->Add(routeEndChoice, 0, wxEXPAND | wxALL, 4);

        auto* btnRoute = new wxButton(panel, wxID_ANY, "Animate Shortest Route");
        btnRoute->SetBackgroundColour(kCrimson);
        btnRoute->SetForegroundColour(*wxWHITE);

        auto* btnReset = new wxButton(panel, wxID_ANY, "Reset Map");
        btnReset->SetBackgroundColour(kNavy);
        btnReset->SetForegroundColour(*wxWHITE);

        ctrlBox->Add(btnRoute, 0, wxEXPAND | wxALL, 6);
        ctrlBox->Add(btnReset, 0, wxEXPAND | wxALL, 6);

        auto* statusCard = new wxPanel(panel, wxID_ANY, wxDefaultPosition, wxSize(220, 95), wxBORDER_SIMPLE);
        statusCard->SetBackgroundColour(wxColour(240, 244, 249));
        auto* scSizer = new wxBoxSizer(wxVERTICAL);
        mapStatusLbl = new wxStaticText(statusCard, wxID_ANY, "Status: Idle\nClick 'Trigger Accident' to begin.");
        mapStatusLbl->SetForegroundColour(kTextDark);
        scSizer->Add(mapStatusLbl, 1, wxALL | wxEXPAND, 10);
        statusCard->SetSizer(scSizer);

        ctrlBox->AddSpacer(10);
        ctrlBox->Add(statusCard, 0, wxEXPAND | wxALL, 6);

        sizer->Add(mapPanel, 1, wxEXPAND | wxALL, 12);
        sizer->Add(ctrlBox, 0, wxEXPAND | wxALL, 12);
        panel->SetSizer(sizer);

        mapPanel->onPhaseComplete = [this](DispatchPhase finished, int hospNode) {
            if (finished == DispatchPhase::AmbulanceToAccident) {
                double bestDist = 0;
                int nearestHosp = manager.findNearestHospitalNode(mapPanel->accidentNode, bestDist);
                if (nearestHosp == -1) nearestHosp = 4;

                DynamicArray<int> path;
                double d = 0;
                manager.getShortestPath(mapPanel->accidentNode, nearestHosp, path, d);
                mapStatusLbl->SetLabel(wxString::Format(
                    "Patient picked up!\nDriving to Hospital N%d\nDist: %.1f km", nearestHosp, d));
                mapPanel->startAnimation(path, DispatchPhase::AmbulanceToHospital, nearestHosp);
            }
            else if (finished == DispatchPhase::AmbulanceToHospital) {
                wxArrayString groups = bloodGroups();
                wxSingleChoiceDialog dlg(this,
                    wxString::Format("Ambulance arrived at Hospital N%d.\nSelect blood group needed for patient:", hospNode),
                    "Patient Intake — Blood Request", groups);
                wxString needed = "O+";
                if (dlg.ShowModal() == wxID_OK) needed = dlg.GetStringSelection();

                manager.addBloodRequest(BloodRequest(nextAutoReqId++, 201, 1, 1,
                                                     CustomString(needed.mb_str()), "2026-12-31 02:00"));
                BloodUnit matched = manager.dispatchMatchingUnit(CustomString(needed.mb_str()));

                DynamicArray<int> vanPath;
                double dist = 0;
                manager.getShortestPath(0, hospNode, vanPath, dist);

                mapStatusLbl->SetLabel(wxString::Format(
                    "Blood Van dispatched!\nGroup: %s | Dist: %.1f km\nRoute: N0 -> ... -> N%d",
                    needed, dist, hospNode));
                mapPanel->startAnimation(vanPath, DispatchPhase::BloodVanToHospital, hospNode);
                SetStatusText(wxString::Format("Dispatched %s blood from Hub to Hospital N%d.", needed, hospNode));
            }
            else if (finished == DispatchPhase::BloodVanToHospital) {
                mapStatusLbl->SetLabel("Mission Complete!\nBlood delivered to hospital.");
                SetStatusText("Emergency dispatch & cold-chain blood delivery complete.");
            }
        };

        btnAccident->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            int acc = accNodeChoice->GetSelection();
            mapPanel->accidentNode = acc;

            DynamicArray<int> path;
            double dist = 0;
            manager.getShortestPath(0, acc, path, dist);

            mapStatusLbl->SetLabel(wxString::Format(
                "ACCIDENT at N%d!\nAmbulance dispatched from Hub N0\nDist: %.1f km", acc, dist));
            SetStatusText(wxString::Format("Ambulance en route to Accident at N%d (%.1f km).", acc, dist));
            mapPanel->startAnimation(path, DispatchPhase::AmbulanceToAccident);
        });

        btnRoute->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            int s = routeStartChoice->GetSelection();
            int t = routeEndChoice->GetSelection();
            DynamicArray<int> path;
            double dist = 0;
            manager.getShortestPath(s, t, path, dist);

            mapStatusLbl->SetLabel(wxString::Format("Shortest Route:\nN%d -> N%d (%.1f km)", s, t, dist));
            mapPanel->startAnimation(path, DispatchPhase::BloodVanToHospital, t);
        });

        btnReset->Bind(wxEVT_BUTTON, [this](wxCommandEvent&) {
            mapPanel->resetMap();
            mapStatusLbl->SetLabel("Status: Idle");
        });

        return panel;
    }

    void refreshTables() {
        donorList->DeleteAllItems();
        const DynamicArray<int>& dIds = manager.getDonorIds();
        for (int i = 0; i < dIds.size(); i++) {
            Donor* d = manager.findDonor(dIds[i]);
            if (!d) continue;
            long row = donorList->InsertItem(i, wxString::Format("%d", d->getId()));
            donorList->SetItem(row, 1, d->getName().c_str());
            donorList->SetItem(row, 2, d->getBloodGroup().c_str());
            donorList->SetItem(row, 3, d->getCity().c_str());
            donorList->SetItem(row, 4, wxString::Format("N%d", d->getNodeIndex()));
        }

        hospList->DeleteAllItems();
        const DynamicArray<int>& hIds = manager.getHospitalIds();
        for (int i = 0; i < hIds.size(); i++) {
            Hospital* h = manager.findHospital(hIds[i]);
            if (!h) continue;
            long row = hospList->InsertItem(i, wxString::Format("%d", h->getId()));
            hospList->SetItem(row, 1, h->getName().c_str());
            hospList->SetItem(row, 2, h->getCity().c_str());
            hospList->SetItem(row, 3, wxString::Format("N%d", h->getNodeIndex()));
        }
    }
};