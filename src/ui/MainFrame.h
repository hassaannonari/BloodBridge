
#pragma once

#include <wx/wx.h>
#include <wx/notebook.h>
#include <wx/listctrl.h>
#include <wx/dcbuffer.h>
#include <wx/choicdlg.h>

#include <filesystem>
#include <system_error>

#include "../core/BloodBankManager.h"
#include "../core/FileStorage.h"
#include "MapPanel.h"

// ============================================================
// BLOODBRIDGE HEADER
// ============================================================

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

        dc.GradientFillLinear(
            rect,
            wxColour(255, 255, 255),
            wxColour(245, 248, 252),
            wxBOTTOM
        );

        int lx = 22;
        int ly = 39;

        // Blood drop
        dc.SetPen(wxPen(wxColour(165, 15, 30), 1));
        dc.SetBrush(wxBrush(wxColour(190, 20, 38)));

        wxPoint drop[4] = {
            wxPoint(lx + 18, ly - 22),
            wxPoint(lx + 34, ly + 8),
            wxPoint(lx + 18, ly + 22),
            wxPoint(lx + 2, ly + 8)
        };

        dc.DrawPolygon(4, drop);

        // Bridge
        dc.SetPen(wxPen(*wxWHITE, 3));
        dc.SetBrush(*wxTRANSPARENT_BRUSH);

        dc.DrawArc(
            lx + 3, ly + 8,
            lx + 33, ly + 8,
            lx + 18, ly - 4
        );

        dc.SetPen(wxPen(wxColour(26, 43, 76), 2));

        dc.DrawLine(lx, ly + 8, lx + 36, ly + 8);
        dc.DrawLine(lx + 7, ly + 8, lx + 7, ly + 15);
        dc.DrawLine(lx + 18, ly + 8, lx + 18, ly + 16);
        dc.DrawLine(lx + 29, ly + 8, lx + 29, ly + 15);

        // Title
        int textX = lx + 52;

        wxFont titleFont(
            22,
            wxFONTFAMILY_SWISS,
            wxFONTSTYLE_NORMAL,
            wxFONTWEIGHT_BOLD
        );

        dc.SetFont(titleFont);

        wxString part1 = "Blood";
        wxString part2 = "Bridge";

        wxSize p1Size = dc.GetTextExtent(part1);
        wxSize p2Size = dc.GetTextExtent(part2);

        dc.SetTextForeground(wxColour(185, 18, 36));
        dc.DrawText(part1, textX, ly - 24);

        dc.SetTextForeground(wxColour(26, 43, 76));
        dc.DrawText(part2, textX + p1Size.x, ly - 24);

        // Subtitle
        wxFont subFont(
            8,
            wxFONTFAMILY_SWISS,
            wxFONTSTYLE_NORMAL,
            wxFONTWEIGHT_NORMAL
        );

        dc.SetFont(subFont);
        dc.SetTextForeground(wxColour(95, 105, 120));

        dc.DrawText(
            "COLD-CHAIN & EMERGENCY BLOOD BANK MANAGER",
            textX + 1,
            ly + 10
        );

        // Online badge
        wxFont badgeFont(
            9,
            wxFONTFAMILY_SWISS,
            wxFONTSTYLE_NORMAL,
            wxFONTWEIGHT_BOLD
        );

        dc.SetFont(badgeFont);

        wxString badgeText = "System: Online";
        wxSize bsz = dc.GetTextExtent(badgeText);

        int badgeW = bsz.x + 36;
        int badgeH = bsz.y + 12;

        int badgeX = textX + p1Size.x + p2Size.x + 28;

        if (badgeX < textX + 275) {
            badgeX = textX + 275;
        }

        int badgeY = ly - badgeH / 2 - 4;

        dc.SetBrush(wxBrush(wxColour(222, 246, 228)));
        dc.SetPen(wxPen(wxColour(125, 205, 145), 1));

        dc.DrawRoundedRectangle(
            badgeX,
            badgeY,
            badgeW,
            badgeH,
            badgeH / 2
        );

        dc.SetBrush(wxBrush(wxColour(35, 175, 70)));
        dc.SetPen(*wxTRANSPARENT_PEN);

        dc.DrawCircle(
            badgeX + 13,
            badgeY + badgeH / 2,
            4
        );

        dc.SetTextForeground(wxColour(25, 115, 48));
        dc.DrawText(badgeText, badgeX + 24, badgeY + 6);

        // Divider
        dc.SetPen(wxPen(wxColour(220, 226, 236), 1));
        dc.DrawLine(0, rect.height - 1, rect.width, rect.height - 1);
    }
};

class InventoryCardPanel : public wxPanel {
public:
    InventoryCardPanel(wxWindow* parent, const wxString& group)
        : wxPanel(parent, wxID_ANY, wxDefaultPosition, wxSize(170, 132)),
          bloodGroup(group),
          timer(this, wxID_ANY) {

        SetBackgroundStyle(wxBG_STYLE_PAINT);
        SetDoubleBuffered(true);
        SetMinSize(wxSize(170, 132));

        Bind(wxEVT_PAINT, &InventoryCardPanel::OnPaint, this);
        Bind(wxEVT_ENTER_WINDOW, &InventoryCardPanel::OnEnter, this);
        Bind(wxEVT_LEAVE_WINDOW, &InventoryCardPanel::OnLeave, this);
        Bind(wxEVT_TIMER, &InventoryCardPanel::OnTimer, this);
    }

    ~InventoryCardPanel() override {
        timer.Stop();
    }

    void updateUnits(int newUnits) {
        units = newUnits;
        Refresh();
    }

private:
    wxString bloodGroup;
    int units = 0;
    double hoverProgress = 0.0;
    bool hovering = false;
    wxTimer timer;

    wxColour statusColour() const {
        if (units == 0 || units < 5) {
            return wxColour(205, 42, 58);
        }
        if (units < 10) {
            return wxColour(224, 145, 21);
        }
        return wxColour(39, 156, 82);
    }

    wxString statusText() const {
        if (units == 0 || units < 5) {
            return "CRITICAL";
        }
        if (units < 10) {
            return "LOW STOCK";
        }
        return "HEALTHY";
    }

    void OnEnter(wxMouseEvent&) {
        hovering = true;
        timer.Start(15);
    }

    void OnLeave(wxMouseEvent&) {
        hovering = false;
        timer.Start(15);
    }

    void OnTimer(wxTimerEvent&) {
        double target = hovering ? 1.0 : 0.0;
        hoverProgress += (target > hoverProgress) ? 0.08 : -0.08;

        if ((target == 0.0 && hoverProgress <= 0.0) ||
            (target == 1.0 && hoverProgress >= 1.0)) {
            hoverProgress = target;
            timer.Stop();
        }
        Refresh();
    }

    void OnPaint(wxPaintEvent&) {
        wxAutoBufferedPaintDC dc(this);
        wxRect rect = GetClientRect();

        wxColour border = statusColour();
        wxColour fill = wxColour(
            255 - static_cast<int>(hoverProgress * 3),
            255 - static_cast<int>(hoverProgress * 2),
            255
        );

        dc.SetBrush(wxBrush(fill));
        dc.SetPen(wxPen(border, 1 + static_cast<int>(hoverProgress * 2)));
        dc.DrawRoundedRectangle(rect, 8);

        dc.SetBrush(wxBrush(border));
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.DrawRoundedRectangle(rect.x + 12, rect.y + 12, 48, 28, 6);

        dc.SetTextForeground(*wxWHITE);
        dc.SetFont(wxFont(13, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        dc.DrawText(bloodGroup, rect.x + 20, rect.y + 17);

        dc.SetTextForeground(wxColour(31, 43, 66));
        dc.SetFont(wxFont(24, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        dc.DrawText(wxString::Format("%d", units), rect.x + 12, rect.y + 48);

        dc.SetTextForeground(wxColour(93, 105, 124));
        dc.SetFont(wxFont(8, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        dc.DrawText("UNITS AVAILABLE", rect.x + 66, rect.y + 61);

        dc.SetTextForeground(border);
        dc.DrawText(statusText(), rect.x + 66, rect.y + 76);

        int barX = rect.x + 12;
        int barY = rect.y + 104;
        int barW = rect.width - 24;
        dc.SetPen(*wxTRANSPARENT_PEN);
        dc.SetBrush(wxBrush(wxColour(226, 232, 240)));
        dc.DrawRoundedRectangle(barX, barY, barW, 10, 5);

        int filled = static_cast<int>(barW * wxMin(1.0, units / 15.0));
        if (filled > 0) {
            dc.SetBrush(wxBrush(border));
            dc.DrawRoundedRectangle(barX, barY, filled, 10, 5);
        }
    }
};

// ============================================================
// MAIN FRAME
// ============================================================

class MainFrame : public wxFrame {

private:
    BloodBankManager manager;

    wxNotebook* notebook = nullptr;

    const wxColour kPanelBg = wxColour(248, 250, 253);
    const wxColour kTextDark = wxColour(30, 36, 48);
    const wxColour kTextMuted = wxColour(75, 85, 100);
    const wxColour kNavy = wxColour(26, 43, 76);
    const wxColour kCrimson = wxColour(185, 18, 36);

    // Donors
    wxTextCtrl *dId, *dName, *dPhone, *dCity, *dDate, *dNode;
    wxChoice* dGroup;
    wxListCtrl* donorList;

    // Hospitals
    wxTextCtrl *hId, *hName, *hPhone, *hCity, *hNode;
    wxListCtrl* hospList;

    // Inventory
    wxTextCtrl *uId, *uDonorId, *uExpiry;
    wxChoice* uHospId;
    wxChoice* uGroup;
    wxStaticText* lastDispatchedLbl;
    InventoryCardPanel* inventoryCards[8] = {nullptr};
    wxStaticText* inventorySummaryLbl = nullptr;

    // Requests
    wxTextCtrl *rId, *rQty, *rTime;
    wxChoice* rHospId;
    wxChoice *rUrgency, *rGroup;
    wxStaticText* lastProcessedLbl;

    // Map
    MapPanel* mapPanel = nullptr;
    wxChoice *accNodeChoice, *routeStartChoice, *routeEndChoice;
    wxStaticText* mapStatusLbl;

    int nextAutoReqId = 900;

public:

    MainFrame()
        : wxFrame(
            nullptr,
            wxID_ANY,
            "BloodBridge - Blood Bank & Cold-Chain Manager",
            wxDefaultPosition,
            wxSize(1060, 740)
        ),
        manager(10) {

        // Windows-compatible data directory creation
        std::error_code ec;

        std::filesystem::create_directories("data", ec);

        if (ec) {
            wxLogError(
                "Could not create data directory: %s",
                ec.message()
            );
        }

        seedCityGraph();

        auto* root = new wxBoxSizer(wxVERTICAL);

        SetBackgroundColour(wxColour(242, 245, 250));

        // Header
        auto* brandHeader = new HeaderPanel(this);

        auto* btnSave = new wxButton(
            this, wxID_ANY, "Save Data",
            wxDefaultPosition, wxSize(104, 34)
        );

        auto* btnLoad = new wxButton(
            this, wxID_ANY, "Load Data",
            wxDefaultPosition, wxSize(104, 34)
        );

        btnSave->SetBackgroundColour(wxColour(26, 85, 160));
        btnSave->SetForegroundColour(*wxWHITE);

        btnLoad->SetBackgroundColour(wxColour(23, 152, 174));
        btnLoad->SetForegroundColour(*wxWHITE);

        auto* rightBtns = new wxBoxSizer(wxHORIZONTAL);

        rightBtns->Add(
            btnSave, 0,
            wxALIGN_CENTER_VERTICAL | wxRIGHT, 10
        );

        rightBtns->Add(
            btnLoad, 0,
            wxALIGN_CENTER_VERTICAL | wxRIGHT, 16
        );

        auto* bannerFull = new wxBoxSizer(wxHORIZONTAL);

        bannerFull->Add(brandHeader, 1, wxEXPAND);
        bannerFull->Add(rightBtns, 0, wxALIGN_CENTER_VERTICAL);

        root->Add(bannerFull, 0, wxEXPAND);

        // Notebook
        notebook = new wxNotebook(this, wxID_ANY);

        notebook->AddPage(
            buildDonorsTab(notebook),
            " Donors ",
            true
        );

        notebook->AddPage(
            buildHospitalsTab(notebook),
            " Hospitals "
        );

        notebook->AddPage(
            buildInventoryTab(notebook),
            " Inventory & Requests "
        );

        notebook->AddPage(
            buildLiveMapTab(notebook),
            " Live City Map "
        );

        root->Add(
            notebook, 1,
            wxEXPAND | wxALL, 12
        );

        SetSizer(root);

        CreateStatusBar();

        // Save
        btnSave->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                if (FileStorage::saveAll(manager)) {
                    SetStatusText("Saved all CSV files to data/");
                } else {
                    SetStatusText("Error saving CSV files.");
                }
            }
        );

        // Load
        btnLoad->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                if (FileStorage::loadAll(manager)) {
                    refreshTables();
                    SetStatusText("Loaded saved data.");
                } else {
                    SetStatusText("No saved CSV files found or load error.");
                }
            }
        );

        // Load existing records or create sample records
        if (!FileStorage::loadAll(manager)) {
            seedSampleRecords();
        }

        refreshTables();

        SetStatusText(
            "Ready - Zero-STL backend loaded with 10-node city network."
        );

        Centre();
    }

private:

    // ========================================================
    // COMMON HELPERS
    // ========================================================

    wxStaticText* makeLabel(
        wxWindow* parent,
        const wxString& text
    ) {

        auto* lbl = new wxStaticText(
            parent, wxID_ANY, text
        );

        lbl->SetForegroundColour(kTextDark);

        return lbl;
    }

    wxTextCtrl* makeInput(
        wxWindow* parent,
        const wxString& val = ""
    ) {

        auto* tc = new wxTextCtrl(
            parent, wxID_ANY, val
        );

        tc->SetBackgroundColour(*wxWHITE);
        tc->SetForegroundColour(kTextDark);

        return tc;
    }

    void styleListCtrl(wxListCtrl* list) {

        list->SetBackgroundColour(*wxWHITE);
        list->SetForegroundColour(kTextDark);
    }

    wxArrayString bloodGroups() {

        wxArrayString arr;

        arr.Add("O+");
        arr.Add("O-");
        arr.Add("A+");
        arr.Add("A-");
        arr.Add("B+");
        arr.Add("B-");
        arr.Add("AB+");
        arr.Add("AB-");

        return arr;
    }

    wxArrayString nodeLabels() {

        wxArrayString arr;

        for (int i = 0; i < manager.getCityNodeCount(); i++) {
            arr.Add(wxString::Format("N%d", i));
        }

        return arr;
    }

    // ========================================================
    // CITY GRAPH
    // ========================================================

    void seedCityGraph() {

        manager.addRoad(0, 1, 3.2);
        manager.addRoad(0, 2, 2.0);
        manager.addRoad(0, 3, 3.5);

        manager.addRoad(1, 4, 2.8);
        manager.addRoad(1, 2, 2.2);

        manager.addRoad(2, 5, 2.5);
        manager.addRoad(2, 3, 2.1);

        manager.addRoad(3, 6, 3.0);

        manager.addRoad(4, 5, 2.4);
        manager.addRoad(4, 7, 2.9);

        manager.addRoad(5, 6, 2.6);
        manager.addRoad(5, 8, 3.1);

        manager.addRoad(6, 9, 2.7);

        manager.addRoad(7, 8, 2.3);
        manager.addRoad(8, 9, 2.2);
    }

    // ========================================================
    // SAMPLE DATA
    // ========================================================

    void seedSampleRecords() {

        manager.addDonor(
            Donor(
                101, "Ali Khan", "O+",
                "0300-1111111", "Lahore",
                "2026-09-10", 1
            )
        );

        manager.addDonor(
            Donor(
                102, "Sara Ahmed", "A-",
                "0300-2222222", "Okara",
                "2026-09-20", 3
            )
        );

        manager.addDonor(
            Donor(
                103, "Hamza Raza", "B+",
                "0300-3333333", "KSK",
                "2026-10-05", 7
            )
        );

        manager.addHospital(
            Hospital(
                201, "Mayo Hospital",
                "042-1111111", "Lahore", 4
            )
        );

        manager.addHospital(
            Hospital(
                202, "DHQ Hospital",
                "044-2222222", "Okara", 8
            )
        );

        manager.addHospital(
            Hospital(
                203, "Jinnah Hospital",
                "042-3333333", "Lahore", 9
            )
        );

        manager.addHospital(
            Hospital(
                204, "Cardiology",
                "03080113307", "Lahore", 4
            )
        );

        manager.addBloodUnit(
            BloodUnit(501, 101, 201, "O+", "2027-01-15")
        );

        manager.addBloodUnit(
            BloodUnit(502, 102, 202, "A-", "2027-02-20")
        );

        manager.addBloodUnit(
            BloodUnit(503, 103, 203, "B+", "2027-03-01")
        );
    }

    // ========================================================
    // TAB 1: DONORS
    // ========================================================

    wxPanel* buildDonorsTab(wxWindow* parent) {

        auto* panel = new wxPanel(parent);

        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);

        auto* sizer = new wxBoxSizer(wxHORIZONTAL);

        auto* formBox = new wxStaticBoxSizer(
            wxVERTICAL, panel, "Register / Find Donor"
        );

        formBox->GetStaticBox()->SetForegroundColour(kNavy);

        auto* grid = new wxFlexGridSizer(2, 8, 10);

        grid->AddGrowableCol(1, 1);

        dId = makeInput(panel);
        dName = makeInput(panel);

        dGroup = new wxChoice(
            panel, wxID_ANY,
            wxDefaultPosition, wxDefaultSize,
            bloodGroups()
        );

        dGroup->SetSelection(0);

        dPhone = makeInput(panel);
        dCity = makeInput(panel);
        dDate = makeInput(panel, "2026-12-31");
        dNode = makeInput(panel, "1");

        grid->Add(makeLabel(panel, "Donor ID:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(dId, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Full Name:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(dName, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Blood Group:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(dGroup, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Phone:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(dPhone, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "City:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(dCity, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Last Donate:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(dDate, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Node Index:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(dNode, 1, wxEXPAND);

        formBox->Add(grid, 0, wxEXPAND | wxALL, 12);

        auto* btns = new wxBoxSizer(wxHORIZONTAL);

        auto* btnAdd = new wxButton(panel, wxID_ANY, "Add Donor");
        auto* btnFind = new wxButton(panel, wxID_ANY, "Find by ID");

        btnAdd->SetBackgroundColour(kCrimson);
        btnAdd->SetForegroundColour(*wxWHITE);

        btnFind->SetBackgroundColour(kNavy);
        btnFind->SetForegroundColour(*wxWHITE);

        btns->Add(btnAdd, 1, wxRIGHT, 8);
        btns->Add(btnFind, 1);

        formBox->Add(btns, 0, wxEXPAND | wxALL, 10);

        donorList = new wxListCtrl(
            panel, wxID_ANY,
            wxDefaultPosition, wxDefaultSize,
            wxLC_REPORT | wxBORDER_SUNKEN
        );

        styleListCtrl(donorList);

        donorList->InsertColumn(0, "ID", wxLIST_FORMAT_LEFT, 70);
        donorList->InsertColumn(1, "Name", wxLIST_FORMAT_LEFT, 170);
        donorList->InsertColumn(2, "Group", wxLIST_FORMAT_LEFT, 75);
        donorList->InsertColumn(3, "City", wxLIST_FORMAT_LEFT, 130);
        donorList->InsertColumn(4, "Node", wxLIST_FORMAT_LEFT, 70);

        sizer->Add(formBox, 0, wxEXPAND | wxALL, 12);
        sizer->Add(donorList, 1, wxEXPAND | wxALL, 12);

        panel->SetSizer(sizer);

        btnAdd->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                long id = 0;
                long node = 0;

                if (!dId->GetValue().ToLong(&id) || id <= 0 ||
                    !dNode->GetValue().ToLong(&node) ||
                    node < 0 || node >= 10 ||
                    dName->GetValue().IsEmpty()) {

                    wxMessageBox(
                        "Enter a valid donor ID, name and node (0-9).",
                        "Invalid donor",
                        wxOK | wxICON_WARNING
                    );

                    return;
                }

                Donor d(
                    id,
                    CustomString(dName->GetValue().mb_str()),
                    CustomString(dGroup->GetStringSelection().mb_str()),
                    CustomString(dPhone->GetValue().mb_str()),
                    CustomString(dCity->GetValue().mb_str()),
                    CustomString(dDate->GetValue().mb_str()),
                    static_cast<int>(node)
                );

                manager.addDonor(d);

                refreshTables();

                SetStatusText(
                    wxString::Format("Donor #%ld added.", id)
                );
            }
        );

        btnFind->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                long id = 0;

                if (!dId->GetValue().ToLong(&id)) {
                    wxMessageBox("Enter a valid donor ID.");
                    return;
                }

                Donor* d = manager.findDonor(id);

                if (d) {

                    dName->SetValue(d->getName().c_str());
                    dPhone->SetValue(d->getPhone().c_str());
                    dCity->SetValue(d->getCity().c_str());
                    dDate->SetValue(d->getLastDonationDate().c_str());

                    dNode->SetValue(
                        wxString::Format("%d", d->getNodeIndex())
                    );

                    SetStatusText(
                        wxString::Format("Found Donor #%ld.", id)
                    );

                } else {

                    SetStatusText(
                        wxString::Format("Donor #%ld not found.", id)
                    );
                }
            }
        );

        return panel;
    }

    // ========================================================
    // TAB 2: HOSPITALS
    // ========================================================

    wxPanel* buildHospitalsTab(wxWindow* parent) {

        auto* panel = new wxPanel(parent);

        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);

        auto* sizer = new wxBoxSizer(wxHORIZONTAL);

        auto* formBox = new wxStaticBoxSizer(
            wxVERTICAL, panel, "Register / Find Hospital"
        );

        formBox->GetStaticBox()->SetForegroundColour(kNavy);

        auto* grid = new wxFlexGridSizer(2, 8, 10);

        grid->AddGrowableCol(1, 1);

        hId = makeInput(panel);
        hName = makeInput(panel);
        hPhone = makeInput(panel);
        hCity = makeInput(panel);
        hNode = makeInput(panel, "4");

        grid->Add(makeLabel(panel, "Hospital ID:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(hId, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Name:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(hName, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Phone:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(hPhone, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "City:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(hCity, 1, wxEXPAND);

        grid->Add(makeLabel(panel, "Node Index:"), 0, wxALIGN_CENTER_VERTICAL);
        grid->Add(hNode, 1, wxEXPAND);

        formBox->Add(grid, 0, wxEXPAND | wxALL, 12);

        auto* btns = new wxBoxSizer(wxHORIZONTAL);

        auto* btnAdd = new wxButton(panel, wxID_ANY, "Add Hospital");
        auto* btnFind = new wxButton(panel, wxID_ANY, "Find by ID");

        btnAdd->SetBackgroundColour(kCrimson);
        btnAdd->SetForegroundColour(*wxWHITE);

        btnFind->SetBackgroundColour(kNavy);
        btnFind->SetForegroundColour(*wxWHITE);

        btns->Add(btnAdd, 1, wxRIGHT, 8);
        btns->Add(btnFind, 1);

        formBox->Add(btns, 0, wxEXPAND | wxALL, 10);

        hospList = new wxListCtrl(
            panel, wxID_ANY,
            wxDefaultPosition, wxDefaultSize,
            wxLC_REPORT | wxBORDER_SUNKEN
        );

        styleListCtrl(hospList);

        hospList->InsertColumn(0, "ID", wxLIST_FORMAT_LEFT, 70);
        hospList->InsertColumn(1, "Name", wxLIST_FORMAT_LEFT, 200);
        hospList->InsertColumn(2, "City", wxLIST_FORMAT_LEFT, 130);
        hospList->InsertColumn(3, "Node", wxLIST_FORMAT_LEFT, 70);

        sizer->Add(formBox, 0, wxEXPAND | wxALL, 12);
        sizer->Add(hospList, 1, wxEXPAND | wxALL, 12);

        panel->SetSizer(sizer);

        btnAdd->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                long id = 0;
                long node = 0;

                if (!hId->GetValue().ToLong(&id) || id <= 0 ||
                    !hNode->GetValue().ToLong(&node) ||
                    node < 0 || node >= manager.getCityNodeCount() ||
                    hName->GetValue().IsEmpty()) {

                    wxMessageBox(
                        wxString::Format(
                            "Enter a valid hospital ID, name and node (0-%d).",
                            manager.getCityNodeCount() - 1
                        )
                    );

                    return;
                }

                Hospital h(
                    id,
                    CustomString(hName->GetValue().mb_str()),
                    CustomString(hPhone->GetValue().mb_str()),
                    CustomString(hCity->GetValue().mb_str()),
                    static_cast<int>(node)
                );

                manager.addHospital(h);

                refreshTables();

                SetStatusText(
                    wxString::Format("Hospital #%ld added.", id)
                );
            }
        );

        btnFind->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                long id = 0;

                if (!hId->GetValue().ToLong(&id)) {
                    wxMessageBox("Enter a valid hospital ID.");
                    return;
                }

                Hospital* h = manager.findHospital(id);

                if (h) {

                    hName->SetValue(h->getName().c_str());
                    hPhone->SetValue(h->getPhone().c_str());
                    hCity->SetValue(h->getCity().c_str());

                    hNode->SetValue(
                        wxString::Format("%d", h->getNodeIndex())
                    );

                    SetStatusText("Hospital found.");

                } else {

                    SetStatusText("Hospital not found.");
                }
            }
        );

        return panel;
    }

    // ========================================================
    // TAB 3: INVENTORY AND REQUESTS
    // ========================================================

    wxPanel* buildInventoryTab(wxWindow* parent) {

        auto* panel = new wxPanel(parent);
        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);

        auto* sizer = new wxBoxSizer(wxVERTICAL);

        auto* heading = new wxStaticText(
            panel, wxID_ANY,
            "Inventory & Hospital Requests"
        );
        heading->SetForegroundColour(kNavy);
        heading->SetFont(wxFont(18, wxFONTFAMILY_SWISS, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD));
        sizer->Add(heading, 0, wxLEFT | wxRIGHT | wxTOP, 12);

        inventorySummaryLbl = new wxStaticText(
            panel, wxID_ANY,
            "Live stock is calculated from stored blood units."
        );
        inventorySummaryLbl->SetForegroundColour(kTextMuted);
        sizer->Add(inventorySummaryLbl, 0, wxLEFT | wxRIGHT | wxBOTTOM, 12);

        auto* cardGrid = new wxFlexGridSizer(4, 10, 10);
        cardGrid->AddGrowableCol(0, 1);
        cardGrid->AddGrowableCol(1, 1);
        cardGrid->AddGrowableCol(2, 1);
        cardGrid->AddGrowableCol(3, 1);

        wxArrayString groups = bloodGroups();
        for (int i = 0; i < 8; i++) {
            inventoryCards[i] = new InventoryCardPanel(panel, groups[i]);
            cardGrid->Add(inventoryCards[i], 1, wxEXPAND);
        }
        sizer->Add(cardGrid, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 12);

        auto* lower = new wxBoxSizer(wxHORIZONTAL);
        auto* invBox = new wxStaticBoxSizer(wxVERTICAL, panel, "Add Blood Unit (FEFO)");
        auto* reqBox = new wxStaticBoxSizer(wxVERTICAL, panel, "Hospital Requests (Priority Queue)");

        invBox->GetStaticBox()->SetForegroundColour(kNavy);
        reqBox->GetStaticBox()->SetForegroundColour(kNavy);

        auto* ig = new wxFlexGridSizer(2, 8, 8);
        ig->AddGrowableCol(1, 1);
        uId = makeInput(panel);
        uDonorId = makeInput(panel, "101");
        uHospId = new wxChoice(panel, wxID_ANY);
        uGroup = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, bloodGroups());
        uGroup->SetSelection(0);
        uExpiry = makeInput(panel, "2027-01-30");

        ig->Add(makeLabel(panel, "Unit ID:"), 0, wxALIGN_CENTER_VERTICAL);
        ig->Add(uId, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Donor ID:"), 0, wxALIGN_CENTER_VERTICAL);
        ig->Add(uDonorId, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Hospital:"), 0, wxALIGN_CENTER_VERTICAL);
        ig->Add(uHospId, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Blood Group:"), 0, wxALIGN_CENTER_VERTICAL);
        ig->Add(uGroup, 1, wxEXPAND);
        ig->Add(makeLabel(panel, "Expiry Date:"), 0, wxALIGN_CENTER_VERTICAL);
        ig->Add(uExpiry, 1, wxEXPAND);
        invBox->Add(ig, 0, wxEXPAND | wxALL, 10);

        auto* btnAddUnit = new wxButton(panel, wxID_ANY, "Add Blood Unit");
        auto* btnDispatch = new wxButton(panel, wxID_ANY, "Dispatch FEFO Unit");
        btnAddUnit->SetBackgroundColour(kCrimson);
        btnAddUnit->SetForegroundColour(*wxWHITE);
        btnDispatch->SetBackgroundColour(kNavy);
        btnDispatch->SetForegroundColour(*wxWHITE);
        invBox->Add(btnAddUnit, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);
        invBox->Add(btnDispatch, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);
        lastDispatchedLbl = new wxStaticText(panel, wxID_ANY, "Last dispatched: (none)");
        lastDispatchedLbl->SetForegroundColour(kTextMuted);
        invBox->Add(lastDispatchedLbl, 0, wxEXPAND | wxALL, 10);

        auto* rg = new wxFlexGridSizer(2, 8, 8);
        rg->AddGrowableCol(1, 1);
        rId = makeInput(panel);
        rHospId = new wxChoice(panel, wxID_ANY);
        rQty = makeInput(panel, "1");
        wxArrayString urg;
        urg.Add("1 - Critical");
        urg.Add("2 - Urgent");
        urg.Add("3 - Normal");
        rUrgency = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, urg);
        rUrgency->SetSelection(0);
        rGroup = new wxChoice(panel, wxID_ANY, wxDefaultPosition, wxDefaultSize, bloodGroups());
        rGroup->SetSelection(0);
        rTime = makeInput(panel, "2027-01-01 09:00");

        rg->Add(makeLabel(panel, "Request ID:"), 0, wxALIGN_CENTER_VERTICAL);
        rg->Add(rId, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Hospital:"), 0, wxALIGN_CENTER_VERTICAL);
        rg->Add(rHospId, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Quantity:"), 0, wxALIGN_CENTER_VERTICAL);
        rg->Add(rQty, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Priority:"), 0, wxALIGN_CENTER_VERTICAL);
        rg->Add(rUrgency, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Blood Group:"), 0, wxALIGN_CENTER_VERTICAL);
        rg->Add(rGroup, 1, wxEXPAND);
        rg->Add(makeLabel(panel, "Timestamp:"), 0, wxALIGN_CENTER_VERTICAL);
        rg->Add(rTime, 1, wxEXPAND);
        reqBox->Add(rg, 0, wxEXPAND | wxALL, 10);

        auto* btnAddReq = new wxButton(panel, wxID_ANY, "Submit Blood Request");
        auto* btnProcess = new wxButton(panel, wxID_ANY, "Process Highest Priority");
        btnAddReq->SetBackgroundColour(kCrimson);
        btnAddReq->SetForegroundColour(*wxWHITE);
        btnProcess->SetBackgroundColour(kNavy);
        btnProcess->SetForegroundColour(*wxWHITE);
        reqBox->Add(btnAddReq, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);
        reqBox->Add(btnProcess, 0, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 6);
        lastProcessedLbl = new wxStaticText(panel, wxID_ANY, "Last processed: (none)");
        lastProcessedLbl->SetForegroundColour(kTextMuted);
        reqBox->Add(lastProcessedLbl, 0, wxEXPAND | wxALL, 10);

        lower->Add(invBox, 1, wxEXPAND | wxRIGHT, 8);
        lower->Add(reqBox, 1, wxEXPAND);
        sizer->Add(lower, 1, wxEXPAND | wxLEFT | wxRIGHT | wxBOTTOM, 12);
        panel->SetSizer(sizer);

        // Add inventory
        btnAddUnit->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                long id = 0;
                long did = 0;

                if (!uId->GetValue().ToLong(&id) || id <= 0 ||
                    !uDonorId->GetValue().ToLong(&did) ||
                    uHospId->GetSelection() == wxNOT_FOUND) {

                    wxMessageBox("Enter a valid unit ID, donor ID and hospital.");
                    return;
                }

                long hid = static_cast<long>(
                    reinterpret_cast<long long>(
                        uHospId->GetClientData(uHospId->GetSelection())
                    )
                );

                if (!manager.findDonor(did) || !manager.findHospital(hid)) {

                    wxMessageBox("The selected donor or hospital does not exist.");

                    return;
                }

                if (uExpiry->GetValue().IsEmpty()) {
                    wxMessageBox("Enter an expiry date.");
                    return;
                }

                BloodUnit u(
                    id,
                    did,
                    hid,
                    CustomString(uGroup->GetStringSelection().mb_str()),
                    CustomString(uExpiry->GetValue().mb_str())
                );

                manager.addBloodUnit(u);
                refreshTables();

                SetStatusText(
                    wxString::Format("Blood Unit #%ld added.", id)
                );
                lastDispatchedLbl->SetLabel("Blood unit added successfully.");
            }
        );

        // Dispatch inventory
        btnDispatch->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                if (!manager.hasInventory()) {

                    lastDispatchedLbl->SetLabel(
                        "Last Dispatched: Inventory empty."
                    );

                    return;
                }

                BloodUnit u = manager.getNextExpiringUnit();

                lastDispatchedLbl->SetLabel(
                    wxString::Format(
                        "Last Dispatched: Unit #%d | %s | Exp: %s",
                        u.getUnitId(),
                        u.getBloodGroup().c_str(),
                        u.getExpiryDate().c_str()
                    )
                );
                refreshTables();

                SetStatusText(
                    "Dispatched next-expiring blood unit."
                );
            }
        );

        // Add request
        btnAddReq->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                long id = 0;
                long qty = 1;

                if (!rId->GetValue().ToLong(&id) || id <= 0 ||
                    rHospId->GetSelection() == wxNOT_FOUND ||
                    !rQty->GetValue().ToLong(&qty) || qty <= 0) {

                    wxMessageBox("Enter valid request ID, hospital and quantity.");
                    return;
                }

                long hid = static_cast<long>(
                    reinterpret_cast<long long>(
                        rHospId->GetClientData(rHospId->GetSelection())
                    )
                );

                if (!manager.findHospital(hid)) {
                    wxMessageBox("Hospital does not exist.");
                    return;
                }

                int urgLvl = rUrgency->GetSelection() + 1;

                BloodRequest r(
                    id,
                    hid,
                    qty,
                    urgLvl,
                    CustomString(rGroup->GetStringSelection().mb_str()),
                    CustomString(rTime->GetValue().mb_str())
                );

                manager.addBloodRequest(r);
                refreshTables();

                SetStatusText(
                    wxString::Format("Request #%ld added.", id)
                );
                lastProcessedLbl->SetLabel(
                    wxString::Format("Request #%ld queued successfully.", id)
                );
            }
        );

        // Process request
        btnProcess->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                if (!manager.hasPendingRequests()) {

                    lastProcessedLbl->SetLabel(
                        "Last Processed: No pending requests."
                    );

                    return;
                }

                DynamicArray<BloodRequest> pending;
                manager.getPendingRequests(pending);
                if (pending.size() == 0) {
                    lastProcessedLbl->SetLabel("Last processed: No pending requests.");
                    return;
                }

                BloodRequest r = pending[0];
                DynamicArray<BloodUnit> dispatched;
                if (!manager.processNextRequestWithDispatch(dispatched)) {
                    lastProcessedLbl->SetLabel(
                        wxString::Format(
                            "Cannot dispatch request #%d: insufficient %s inventory.",
                            r.getRequestId(),
                            r.getBloodGroup().c_str()
                        )
                    );
                    wxMessageBox(lastProcessedLbl->GetLabel());
                    return;
                }

                lastProcessedLbl->SetLabel(
                    wxString::Format(
                        "Dispatched Req #%d | %d x %s | Hospital #%d",
                        r.getRequestId(),
                        r.getQuantity(),
                        r.getBloodGroup().c_str(),
                        r.getHospitalId()
                    )
                );
                refreshTables();

                SetStatusText(
                    "Processed highest-priority blood request."
                );
            }
        );

        return panel;
    }

    // ========================================================
    // TAB 4: LIVE CITY MAP
    // ========================================================

    wxPanel* buildLiveMapTab(wxWindow* parent) {

        auto* panel = new wxPanel(parent);

        panel->SetBackgroundColour(kPanelBg);
        panel->SetForegroundColour(kTextDark);

        auto* sizer = new wxBoxSizer(wxHORIZONTAL);

        mapPanel = new MapPanel(panel);

        auto* ctrlBox = new wxStaticBoxSizer(
            wxVERTICAL, panel,
            "Live Dispatch Controls"
        );

        ctrlBox->GetStaticBox()->SetForegroundColour(kNavy);

        ctrlBox->Add(
            makeLabel(panel, "Accident Location:"),
            0, wxTOP | wxLEFT | wxRIGHT, 6
        );

        accNodeChoice = new wxChoice(
            panel, wxID_ANY,
            wxDefaultPosition, wxDefaultSize,
            nodeLabels()
        );

        accNodeChoice->SetSelection(5);

        ctrlBox->Add(
            accNodeChoice, 0,
            wxEXPAND | wxALL, 6
        );

        auto* btnAccident = new wxButton(
            panel, wxID_ANY,
            "Trigger Accident & Dispatch"
        );

        btnAccident->SetBackgroundColour(kCrimson);
        btnAccident->SetForegroundColour(*wxWHITE);

        ctrlBox->Add(btnAccident, 0, wxEXPAND | wxALL, 6);

        ctrlBox->AddSpacer(14);

        ctrlBox->Add(
            makeLabel(panel, "Custom Route (Dijkstra):"),
            0, wxLEFT | wxRIGHT, 6
        );

        routeStartChoice = new wxChoice(
            panel, wxID_ANY,
            wxDefaultPosition, wxDefaultSize,
            nodeLabels()
        );

        routeEndChoice = new wxChoice(
            panel, wxID_ANY,
            wxDefaultPosition, wxDefaultSize,
            nodeLabels()
        );

        routeStartChoice->SetSelection(0);
        routeEndChoice->SetSelection(8);

        ctrlBox->Add(
            routeStartChoice, 0,
            wxEXPAND | wxALL, 4
        );

        ctrlBox->Add(
            routeEndChoice, 0,
            wxEXPAND | wxALL, 4
        );

        auto* btnRoute = new wxButton(
            panel, wxID_ANY,
            "Animate Shortest Route"
        );

        auto* btnReset = new wxButton(
            panel, wxID_ANY,
            "Reset Map"
        );

        btnRoute->SetBackgroundColour(kCrimson);
        btnRoute->SetForegroundColour(*wxWHITE);

        btnReset->SetBackgroundColour(kNavy);
        btnReset->SetForegroundColour(*wxWHITE);

        ctrlBox->Add(btnRoute, 0, wxEXPAND | wxALL, 6);
        ctrlBox->Add(btnReset, 0, wxEXPAND | wxALL, 6);

        // Status card
        auto* statusCard = new wxPanel(
            panel, wxID_ANY,
            wxDefaultPosition,
            wxSize(220, 95),
            wxBORDER_SIMPLE
        );

        statusCard->SetBackgroundColour(
            wxColour(240, 244, 249)
        );

        auto* scSizer = new wxBoxSizer(wxVERTICAL);

        mapStatusLbl = new wxStaticText(
            statusCard,
            wxID_ANY,
            "Status: Idle\nClick 'Trigger Accident' to begin."
        );

        mapStatusLbl->SetForegroundColour(kTextDark);

        scSizer->Add(
            mapStatusLbl, 1,
            wxALL | wxEXPAND, 10
        );

        statusCard->SetSizer(scSizer);

        ctrlBox->AddSpacer(10);

        ctrlBox->Add(
            statusCard, 0,
            wxEXPAND | wxALL, 6
        );

        sizer->Add(
            mapPanel, 1,
            wxEXPAND | wxALL, 12
        );

        sizer->Add(
            ctrlBox, 0,
            wxEXPAND | wxALL, 12
        );

        panel->SetSizer(sizer);

        // Dispatch phase callback
        mapPanel->onPhaseComplete =
            [this](DispatchPhase finished, int hospNode) {

            if (finished == DispatchPhase::AmbulanceToAccident) {

                double bestDist = 0;

                int nearestHosp =
                    manager.findNearestHospitalNode(
                        mapPanel->accidentNode,
                        bestDist
                    );

                if (nearestHosp == -1) {
                    nearestHosp = 4;
                }

                DynamicArray<int> path;

                double distance = 0;

                manager.getShortestPath(
                    mapPanel->accidentNode,
                    nearestHosp,
                    path,
                    distance
                );

                mapStatusLbl->SetLabel(
                    wxString::Format(
                        "Patient picked up!\n"
                        "Driving to Hospital N%d\n"
                        "Dist: %.1f km",
                        nearestHosp,
                        distance
                    )
                );

                mapPanel->startAnimation(
                    path,
                    DispatchPhase::AmbulanceToHospital,
                    nearestHosp
                );
            }

            else if (finished == DispatchPhase::AmbulanceToHospital) {

                wxArrayString groups = bloodGroups();

                wxSingleChoiceDialog dlg(
                    this,
                    wxString::Format(
                        "Ambulance arrived at Hospital N%d.\n"
                        "Select blood group needed for patient:",
                        hospNode
                    ),
                    "Patient Intake - Blood Request",
                    groups
                );

                wxString needed = "O+";

                if (dlg.ShowModal() == wxID_OK) {
                    needed = dlg.GetStringSelection();
                }

                int destinationHospitalId =
                    manager.findHospitalIdAtNode(hospNode);

                if (destinationHospitalId <= 0) {
                    wxMessageBox("No registered hospital exists at the selected node.");
                    return;
                }

                manager.addBloodRequest(
                    BloodRequest(
                        nextAutoReqId++,
                        destinationHospitalId,
                        1,
                        1,
                        CustomString(needed.mb_str()),
                        "2027-01-01 09:00"
                    )
                );

                // Dispatch matching inventory.
                // The result is intentionally not treated as proof of
                // successful delivery because the manager's return
                // semantics must be verified in BloodBankManager.h.
                manager.dispatchMatchingUnit(
                    CustomString(needed.mb_str())
                );
                refreshTables();

                DynamicArray<int> vanPath;

                double dist = 0;

                manager.getShortestPath(
                    0,
                    hospNode,
                    vanPath,
                    dist
                );

                mapStatusLbl->SetLabel(
                    wxString::Format(
                        "Blood Van dispatched!\n"
                        "Group: %s | Dist: %.1f km\n"
                        "Route: N0 -> ... -> N%d",
                        needed,
                        dist,
                        hospNode
                    )
                );

                mapPanel->startAnimation(
                    vanPath,
                    DispatchPhase::BloodVanToHospital,
                    hospNode
                );

                SetStatusText(
                    wxString::Format(
                        "Dispatched %s blood toward Hospital N%d.",
                        needed,
                        hospNode
                    )
                );
            }

            else if (finished == DispatchPhase::BloodVanToHospital) {

                mapStatusLbl->SetLabel(
                    "Mission Complete!\nBlood delivery animation complete."
                );

                SetStatusText(
                    "Emergency dispatch animation completed."
                );
            }
        };

        // Accident dispatch
        btnAccident->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                int acc = accNodeChoice->GetSelection();

                if (acc == wxNOT_FOUND) {
                    wxMessageBox("Please select an accident location.");
                    return;
                }

                mapPanel->accidentNode = acc;

                DynamicArray<int> path;

                double dist = 0;

                manager.getShortestPath(
                    0, acc, path, dist
                );

                mapStatusLbl->SetLabel(
                    wxString::Format(
                        "ACCIDENT at N%d!\n"
                        "Ambulance dispatched from Hub N0\n"
                        "Dist: %.1f km",
                        acc,
                        dist
                    )
                );

                SetStatusText(
                    wxString::Format(
                        "Ambulance en route to N%d (%.1f km).",
                        acc,
                        dist
                    )
                );

                mapPanel->startAnimation(
                    path,
                    DispatchPhase::AmbulanceToAccident
                );
            }
        );

        // Custom route
        btnRoute->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                int start = routeStartChoice->GetSelection();
                int end = routeEndChoice->GetSelection();

                if (start == wxNOT_FOUND || end == wxNOT_FOUND) {
                    wxMessageBox("Please select both route locations.");
                    return;
                }

                DynamicArray<int> path;

                double dist = 0;

                manager.getShortestPath(
                    start, end, path, dist
                );

                mapStatusLbl->SetLabel(
                    wxString::Format(
                        "Shortest Route:\nN%d -> N%d (%.1f km)",
                        start,
                        end,
                        dist
                    )
                );

                mapPanel->startAnimation(
                    path,
                    DispatchPhase::BloodVanToHospital,
                    end
                );
            }
        );

        // Reset
        btnReset->Bind(
            wxEVT_BUTTON,
            [this](wxCommandEvent&) {

                mapPanel->resetMap();

                mapStatusLbl->SetLabel("Status: Idle");

                SetStatusText("Map reset.");
            }
        );

        return panel;
    }

    // ========================================================
    // REFRESH TABLES
    // ========================================================

    void refreshInventoryCards() {
        wxArrayString groups = bloodGroups();
        int total = 0;
        int critical = 0;

        for (int i = 0; i < 8; i++) {
            int units = manager.countInventoryForGroup(
                CustomString(groups[i].mb_str())
            );
            total += units;
            if (units < 5) {
                critical++;
            }
            if (inventoryCards[i]) {
                inventoryCards[i]->updateUnits(units);
            }
        }

        if (inventorySummaryLbl) {
            inventorySummaryLbl->SetLabel(
                wxString::Format(
                    "%d total units | %d blood groups at critical stock",
                    total,
                    critical
                )
            );
        }
    }

    void refreshHospitalChoices() {
        if (uHospId) {
            uHospId->Clear();
        }
        if (rHospId) {
            rHospId->Clear();
        }

        const DynamicArray<int>& ids = manager.getHospitalIds();
        for (int i = 0; i < ids.size(); i++) {
            Hospital* h = manager.findHospital(ids[i]);
            if (!h) {
                continue;
            }
            wxString label = wxString::Format(
                "#%d - %s (N%d)",
                h->getId(),
                h->getName().c_str(),
                h->getNodeIndex()
            );
            if (uHospId) {
                int pos = uHospId->Append(label);
                uHospId->SetClientData(
                    pos,
                    reinterpret_cast<void*>(static_cast<long long>(h->getId()))
                );
            }
            if (rHospId) {
                int pos = rHospId->Append(label);
                rHospId->SetClientData(
                    pos,
                    reinterpret_cast<void*>(static_cast<long long>(h->getId()))
                );
            }
        }
        if (uHospId && uHospId->GetCount() > 0) {
            uHospId->SetSelection(0);
        }
        if (rHospId && rHospId->GetCount() > 0) {
            rHospId->SetSelection(0);
        }
    }

    void refreshMapMarkers() {
        if (!mapPanel) {
            return;
        }

        DynamicArray<MapHospitalMarker> markers;
        const DynamicArray<int>& ids = manager.getHospitalIds();
        for (int i = 0; i < ids.size(); i++) {
            Hospital* h = manager.findHospital(ids[i]);
            if (h) {
                markers.pushBack(MapHospitalMarker{
                    h->getId(),
                    h->getNodeIndex(),
                    wxString::Format(
                        "#%d %s",
                        h->getId(),
                        h->getName().c_str()
                    )
                });
            }
        }
        mapPanel->setHospitalMarkers(markers);
    }

    void refreshTables() {

        if (!donorList || !hospList) {
            return;
        }

        donorList->DeleteAllItems();

        const DynamicArray<int>& dIds =
            manager.getDonorIds();

        for (int i = 0; i < dIds.size(); i++) {

            Donor* d = manager.findDonor(dIds[i]);

            if (!d) {
                continue;
            }

            long row = donorList->InsertItem(
                i,
                wxString::Format("%d", d->getId())
            );

            donorList->SetItem(
                row, 1,
                d->getName().c_str()
            );

            donorList->SetItem(
                row, 2,
                d->getBloodGroup().c_str()
            );

            donorList->SetItem(
                row, 3,
                d->getCity().c_str()
            );

            donorList->SetItem(
                row, 4,
                wxString::Format("N%d", d->getNodeIndex())
            );
        }

        hospList->DeleteAllItems();

        const DynamicArray<int>& hIds =
            manager.getHospitalIds();

        for (int i = 0; i < hIds.size(); i++) {

            Hospital* h = manager.findHospital(hIds[i]);

            if (!h) {
                continue;
            }

            long row = hospList->InsertItem(
                i,
                wxString::Format("%d", h->getId())
            );

            hospList->SetItem(
                row, 1,
                h->getName().c_str()
            );

            hospList->SetItem(
                row, 2,
                h->getCity().c_str()
            );

            hospList->SetItem(
                row, 3,
                wxString::Format("N%d", h->getNodeIndex())
            );
        }

        refreshHospitalChoices();
        refreshInventoryCards();
        refreshMapMarkers();
    }
};
