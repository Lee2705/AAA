#include "Viking.h"

// ================= BASIC =================
OCo::OCo() {
    quan = KHONG;
    phe = TRONG;
    laGoc = false;
    laNgaiVang = false;
}

int BoPhanPhanTich::TinhKhoangCach(int x1, int y1, int x2, int y2) {
    return abs(x1 - x2) + abs(y1 - y2);
}

float BoPhanPhanTich::DanhGiaTheTran(OCo luoi[9][9], int slXamLuoc, int slPhongThu) {
    float diem = 0;
    int vx = 4, vy = 4;

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (luoi[i][j].quan == VUA) {
                vx = i; vy = j;
            }
        }
    }

    int d1 = TinhKhoangCach(vx, vy, 0, 0);
    int d2 = TinhKhoangCach(vx, vy, 0, 8);
    int d3 = TinhKhoangCach(vx, vy, 8, 0);
    int d4 = TinhKhoangCach(vx, vy, 8, 8);
    int kcGanNhat = min(min(d1, d2), min(d3, d4));

    diem += (10 - kcGanNhat) * 4.0;
    diem += slPhongThu * 5.0;
    diem -= slXamLuoc * 3.5;

    return diem;
}

void BoPhanPhanTich::HienThiTiLeThang(float diem) {
    float phanTramVuaThang = 100 / (1 + exp(-diem * 0.1));
    cout << ">> Ti le thang Phe Vua [" << fixed << setprecision(1) << phanTramVuaThang
        << "%] - Phe Xam Luoc [" << 100 - phanTramVuaThang << "%] <<";
}

// ================= BAN CO =================
BanCoViking::BanCoViking() {
    slXamLuoc = 16;
    slPhongThu = 9;
    luotDi = XAM_LUOC;
    troChoiKetThuc = false;
}

void BanCoViking::KhoiTao(int doKho) {
    for (int i = 0; i < 9; i++)
        for (int j = 0; j < 9; j++)
            luoi[i][j] = OCo();

    luoi[0][0].laGoc = luoi[0][8].laGoc = luoi[8][0].laGoc = luoi[8][8].laGoc = true;
    luoi[4][4].laNgaiVang = true;

    luoi[4][4].quan = VUA; luoi[4][4].phe = PHONG_THU;

    int cv[8][2] = { {3,4},{5,4},{4,3},{4,5},{2,4},{6,4},{4,2},{4,6} };
    for (auto p : cv) { luoi[p[0]][p[1]].quan = CAN_VE; luoi[p[0]][p[1]].phe = PHONG_THU; }

    int xl_de[12][2] = { {0,3},{0,4},{0,5},{8,3},{8,4},{8,5},{3,0},{4,0},{5,0},{3,8},{4,8},{5,8} };
    int xl_kho[16][2] = { {0,3},{0,4},{0,5},{1,4},{8,3},{8,4},{8,5},{7,4},{3,0},{4,0},{5,0},{4,1},{3,8},{4,8},{5,8},{4,7} };

    if (doKho == 1) {
        slXamLuoc = 12;
        for (auto p : xl_de) { luoi[p[0]][p[1]].quan = LINH_XAM_LUOC; luoi[p[0]][p[1]].phe = XAM_LUOC; }
    }
    else {
        slXamLuoc = 16;
        for (auto p : xl_kho) { luoi[p[0]][p[1]].quan = LINH_XAM_LUOC; luoi[p[0]][p[1]].phe = XAM_LUOC; }
    }
}

bool BanCoViking::DuongDiHopLe(int x1, int y1, int x2, int y2) {
    if (x1 != x2 && y1 != y2) return false;
    if (luoi[x2][y2].phe != TRONG) return false;

    if (luoi[x2][y2].laGoc && luoi[x1][y1].quan != VUA) return false;
    if (luoi[x2][y2].laNgaiVang && luoi[x1][y1].quan != VUA) return false;

    if (x1 == x2) {
        int minY = min(y1, y2), maxY = max(y1, y2);
        for (int i = minY + 1; i < maxY; i++)
            if (luoi[x1][i].phe != TRONG) return false;
    }
    else {
        int minX = min(x1, x2), maxX = max(x1, x2);
        for (int i = minX + 1; i < maxX; i++)
            if (luoi[i][y1].phe != TRONG) return false;
    }
    return true;
}

bool BanCoViking::LaKeThu(int x, int y, Phe pheHienTai) {
    return (luoi[x][y].phe != TRONG && luoi[x][y].phe != pheHienTai);
}

bool BanCoViking::LaDongMinhHoacGoc(int x, int y, Phe pheHienTai) {
    if (luoi[x][y].laGoc || luoi[x][y].laNgaiVang) return true;
    return luoi[x][y].phe == pheHienTai;
}

void BanCoViking::KiemTraKepThit(int x, int y) {
    Phe pheCuaToi = luoi[x][y].phe;

    if (x >= 2 && LaKeThu(x - 1, y, pheCuaToi) && LaDongMinhHoacGoc(x - 2, y, pheCuaToi)) {
        if (luoi[x - 1][y].quan == VUA) troChoiKetThuc = true;
        luoi[x - 1][y] = OCo();
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x - 1 << "," << y << ")!\n";
    }

    if (x <= 6 && LaKeThu(x + 1, y, pheCuaToi) && LaDongMinhHoacGoc(x + 2, y, pheCuaToi)) {
        if (luoi[x + 1][y].quan == VUA) troChoiKetThuc = true;
        luoi[x + 1][y] = OCo();
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x + 1 << "," << y << ")!\n";
    }

    if (y >= 2 && LaKeThu(x, y - 1, pheCuaToi) && LaDongMinhHoacGoc(x, y - 2, pheCuaToi)) {
        if (luoi[x][y - 1].quan == VUA) troChoiKetThuc = true;
        luoi[x][y - 1] = OCo();
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x << "," << y - 1 << ")!\n";
    }

    if (y <= 6 && LaKeThu(x, y + 1, pheCuaToi) && LaDongMinhHoacGoc(x, y + 2, pheCuaToi)) {
        if (luoi[x][y + 1].quan == VUA) troChoiKetThuc = true;
        luoi[x][y + 1] = OCo();
        (pheCuaToi == XAM_LUOC) ? slPhongThu-- : slXamLuoc--;
        cout << "\n>>> BUUUM! Da khep vong vay, an 1 quan tai (" << x << "," << y + 1 << ")!\n";
    }
}

void BanCoViking::VeBanCo() {
    cout << "\n   0  1  2  3  4  5  6  7  8";
    for (int i = 0; i < 9; i++) {
        cout << "\n" << i << " ";
        for (int j = 0; j < 9; j++) {
            if (luoi[i][j].quan == VUA) cout << " V ";
            else if (luoi[i][j].quan == CAN_VE) cout << " o ";
            else if (luoi[i][j].quan == LINH_XAM_LUOC) cout << " x ";
            else if (luoi[i][j].laGoc || luoi[i][j].laNgaiVang) cout << " + ";
            else cout << " . ";
        }
        if (i == 1) {
            cout << "   [Thong ke] Xam luoc (x) con: " << slXamLuoc;
        }
        else if (i == 2) {
            cout << "   [Thong ke] Phong thu (V,o) con: " << slPhongThu;
        }
        else if (i == 4) {
            cout << "   ";
            float diem = BoPhanPhanTich::DanhGiaTheTran(luoi, slXamLuoc, slPhongThu);
            BoPhanPhanTich::HienThiTiLeThang(diem);
        }
    }
    cout << "\n--------------------------------------------------------------\n";
}

void BanCoViking::ThucHienNuocDi(int x1, int y1, int x2, int y2) {
    if (luoi[x1][y1].phe != luotDi) {
        cout << "Khong phai luot cua ban hoac chon sai quan!\n";
        return;
    }

    if (!DuongDiHopLe(x1, y1, x2, y2)) {
        cout << "Nuoc di khong hop le (Bi chan hoac di cheo)!\n";
        return;
    }

    bool destLaGoc = luoi[x2][y2].laGoc;
    bool destLaNgaiVang = luoi[x2][y2].laNgaiVang;

    luoi[x2][y2] = luoi[x1][y1];
    luoi[x2][y2].laGoc = destLaGoc;
    luoi[x2][y2].laNgaiVang = destLaNgaiVang;

    luoi[x1][y1] = OCo();

    if (luoi[x2][y2].quan == VUA && luoi[x2][y2].laGoc) {
        cout << "\nVUA DA DEN GOC! PHE PHONG THU CHIEN THANG!\n";
        troChoiKetThuc = true;
        return;
    }

    KiemTraKepThit(x2, y2);

    if (troChoiKetThuc && luotDi == XAM_LUOC) {
        cout << "\nVUA DA BI BAT! PHE XAM LUOC CHIEN THANG!\n";
    }

    luotDi = (luotDi == XAM_LUOC) ? PHONG_THU : XAM_LUOC;
}

bool BanCoViking::DaKetThuc() {
    return troChoiKetThuc;
}

int ChuTro::ThietLapLuatChoi() {
    cout << "=== MENU CHU TRO (ADMIN) ===\n";
    cout << "1. Che do Dan thuong (12 Xam luoc - De cho Vua)\n";
    cout << "2. Che do Chien binh (16 Xam luoc - Can bang)\n";
    cout << "Chon do kho (1/2): ";
    int luaChon;
    cin >> luaChon;
    return luaChon;
}

// ================= BOT NANG CAP =================

// Dem so quan dong minh ke canh vi tri (x, y)
// Dung de phat hien quan le loi, de bi kep thit theo chien thuat "The Fork"
int BotViking::DemQuanKeBen(BanCoViking& game, int x, int y, Phe phe) {
    int dx[] = { -1,1,0,0 };
    int dy[] = { 0,0,-1,1 };
    int dem = 0;
    for (int k = 0; k < 4; k++) {
        int nx = x + dx[k], ny = y + dy[k];
        if (nx >= 0 && nx < 9 && ny >= 0 && ny < 9)
            if (game.luoi[nx][ny].phe == phe) dem++;
    }
    return dem;
}

// Kiem tra xem cac goc thoat co bi chan boi quan xam luoc khong
// Theo chien thuat "Watching the Exits": chan goc som de ngan vua thoat
bool BotViking::KiemTraCuaRa(BanCoViking& game, Phe pheCuaBot) {
    int gocX[] = { 0,0,8,8 };
    int gocY[] = { 0,8,0,8 };
    int dx[] = { -1,1,0,0 };
    int dy[] = { 0,0,-1,1 };

    int gocBiChan = 0;
    for (int g = 0; g < 4; g++) {
        bool chanDuoc = false;
        for (int k = 0; k < 4; k++) {
            int nx = gocX[g] + dx[k];
            int ny = gocY[g] + dy[k];
            if (nx >= 0 && nx < 9 && ny >= 0 && ny < 9)
                if (game.luoi[nx][ny].phe == XAM_LUOC) { chanDuoc = true; break; }
        }
        if (chanDuoc) gocBiChan++;
    }
    // Tra ve true neu dang chan duoc tu 2 goc tro len
    return gocBiChan >= 2;
}

// Danh gia mot nuoc di cu the dua tren nhieu tieu chi chien thuat
// Phe phong thu muon diem cao, phe xam luoc muon diem thap
float BotViking::DanhGiaNuocDiBot(BanCoViking& game, Phe pheCuaBot, const NuocDi& nd) {
    int dx[] = { -1,1,0,0 };
    int dy[] = { 0,0,-1,1 };

    // Mo phong nuoc di, giu lai co hieu cua o dich
    OCo quanTam = game.luoi[nd.x2][nd.y2];
    bool flagGoc = game.luoi[nd.x2][nd.y2].laGoc;
    bool flagNgai = game.luoi[nd.x2][nd.y2].laNgaiVang;
    game.luoi[nd.x2][nd.y2] = game.luoi[nd.x1][nd.y1];
    game.luoi[nd.x2][nd.y2].laGoc = flagGoc;
    game.luoi[nd.x2][nd.y2].laNgaiVang = flagNgai;
    game.luoi[nd.x1][nd.y1] = OCo();

    float diem = BoPhanPhanTich::DanhGiaTheTran(game.luoi, game.slXamLuoc, game.slPhongThu);

    // CHIEN THUAT 1: Dem nuoc di cua vua sau nuoc nay
    // Xam luoc phai han che nuoc di vua ("restrict the king's movement")
    // Phong thu muon mo duong cho vua ("break out through the gaps")
    int nuocDiVua = 0;
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (game.luoi[i][j].quan == VUA) {
                for (int h = 0; h < 4; h++) {
                    for (int b = 1; b < 9; b++) {
                        int nx = i + dx[h] * b, ny = j + dy[h] * b;
                        if (nx < 0 || nx >= 9 || ny < 0 || ny >= 9) break;
                        if (game.luoi[nx][ny].phe != TRONG) break;
                        nuocDiVua++;
                    }
                }
            }
        }
    }
    if (pheCuaBot == XAM_LUOC) diem -= nuocDiVua * 3.0f;
    else                        diem += nuocDiVua * 3.0f;

    // CHIEN THUAT 2: Phat quan le loi theo "The Fork"
    // Quan xam luoc khong co dong minh ke canh rat de bi kep thit
    if (pheCuaBot == XAM_LUOC) {
        int dongMinh = DemQuanKeBen(game, nd.x2, nd.y2, XAM_LUOC);
        if (dongMinh == 0) diem += 4.0f;
    }

    // CHIEN THUAT 3: Xam luoc uu tien di quan gan goc de chan duong thoat ("Watching the Exits")
    // Theo tai lieu: 3 quan tao thanh duong cheo chan goc la bat kha xam pham
    if (pheCuaBot == XAM_LUOC) {
        int gocX[] = { 0,0,8,8 };
        int gocY[] = { 0,8,0,8 };
        for (int g = 0; g < 4; g++) {
            if (abs(nd.x2 - gocX[g]) + abs(nd.y2 - gocY[g]) <= 2)
                diem -= 5.0f;
        }
    }

    // CHIEN THUAT 4: Phong thu uu tien tap hop quan theo kieu "The Tower"
    // Bo 4 quan sat nhau tao thanh luy kho pha
    if (pheCuaBot == PHONG_THU) {
        int dongMinhKeBen = DemQuanKeBen(game, nd.x2, nd.y2, PHONG_THU);
        diem += dongMinhKeBen * 2.0f;
    }

    // Hoan tac nuoc di
    game.luoi[nd.x1][nd.y1] = game.luoi[nd.x2][nd.y2];
    game.luoi[nd.x1][nd.y1].laGoc = false;
    game.luoi[nd.x1][nd.y1].laNgaiVang = false;
    game.luoi[nd.x2][nd.y2] = quanTam;

    return diem;
}

// Tim nuoc di tot nhat cua mot phe (dung de du doan phan hoi cua doi thu o tang thu 2)
// Theo chien thuat "Forced Moves": du doan truoc nuoc doi thu se di dau
NuocDi BotViking::TimNuocDiTotNhatSau(BanCoViking& game, Phe phe) {
    vector<NuocDi> ds;
    int dx[] = { -1,1,0,0 };
    int dy[] = { 0,0,-1,1 };

    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (game.luoi[i][j].phe == phe) {
                for (int h = 0; h < 4; h++) {
                    for (int b = 1; b < 9; b++) {
                        int nx = i + dx[h] * b, ny = j + dy[h] * b;
                        if (nx < 0 || nx >= 9 || ny < 0 || ny >= 9) break;
                        if (game.luoi[nx][ny].phe != TRONG) break;
                        if (game.DuongDiHopLe(i, j, nx, ny))
                            ds.push_back({ i,j,nx,ny });
                    }
                }
            }
        }
    }

    if (ds.empty()) return { -1,-1,-1,-1 };

    float best = (phe == PHONG_THU) ? -9999.0f : 9999.0f;
    NuocDi bestMove = ds[0];

    for (const NuocDi& nd : ds) {
        float diem = DanhGiaNuocDiBot(game, phe, nd);
        if (phe == PHONG_THU && diem > best) { best = diem; bestMove = nd; }
        if (phe == XAM_LUOC && diem < best) { best = diem; bestMove = nd; }
    }
    return bestMove;
}

// Ham chinh cua bot: Tim nuoc di tot nhat voi tam nhin 2 nuoc
// Tang 1: thu tung nuoc di cua bot
// Tang 2: du doan nuoc phan hoi tot nhat cua doi thu ("Forced Moves")
// Chon nuoc di o tang 1 co ket qua sau khi doi thu phan hoi la tot nhat cho minh
NuocDi BotViking::TimNuocDiTotNhat(BanCoViking& game, Phe pheCuaBot) {
    vector<NuocDi> ds;
    int dx[] = { -1,1,0,0 };
    int dy[] = { 0,0,-1,1 };
    Phe pheDoiThu = (pheCuaBot == XAM_LUOC) ? PHONG_THU : XAM_LUOC;

    // Sinh tat ca nuoc di hop le cua bot
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 9; j++) {
            if (game.luoi[i][j].phe == pheCuaBot) {
                for (int h = 0; h < 4; h++) {
                    for (int b = 1; b < 9; b++) {
                        int nx = i + dx[h] * b, ny = j + dy[h] * b;
                        if (nx < 0 || nx >= 9 || ny < 0 || ny >= 9) break;
                        if (game.luoi[nx][ny].phe != TRONG) break;
                        if (game.DuongDiHopLe(i, j, nx, ny))
                            ds.push_back({ i,j,nx,ny });
                    }
                }
            }
        }
    }

    if (ds.empty()) return { -1,-1,-1,-1 };

    float best = (pheCuaBot == PHONG_THU) ? -9999.0f : 9999.0f;
    NuocDi bestMove = ds[0];

    for (const NuocDi& nd : ds) {

        // TANG 1: Mo phong nuoc di cua bot, giu lai co hieu cua o dich
        OCo quanTam = game.luoi[nd.x2][nd.y2];
        bool flagGoc = game.luoi[nd.x2][nd.y2].laGoc;
        bool flagNgai = game.luoi[nd.x2][nd.y2].laNgaiVang;
        game.luoi[nd.x2][nd.y2] = game.luoi[nd.x1][nd.y1];
        game.luoi[nd.x2][nd.y2].laGoc = flagGoc;
        game.luoi[nd.x2][nd.y2].laNgaiVang = flagNgai;
        game.luoi[nd.x1][nd.y1] = OCo();

        // TANG 2: Du doan nuoc phan hoi tot nhat cua doi thu
        NuocDi ndDoiThu = TimNuocDiTotNhatSau(game, pheDoiThu);

        float diemSau = 0;
        if (ndDoiThu.x1 != -1) {
            // Mo phong nuoc di cua doi thu, giu lai co hieu o dich
            OCo quanTam2 = game.luoi[ndDoiThu.x2][ndDoiThu.y2];
            bool flagGoc2 = game.luoi[ndDoiThu.x2][ndDoiThu.y2].laGoc;
            bool flagNgai2 = game.luoi[ndDoiThu.x2][ndDoiThu.y2].laNgaiVang;
            game.luoi[ndDoiThu.x2][ndDoiThu.y2] = game.luoi[ndDoiThu.x1][ndDoiThu.y1];
            game.luoi[ndDoiThu.x2][ndDoiThu.y2].laGoc = flagGoc2;
            game.luoi[ndDoiThu.x2][ndDoiThu.y2].laNgaiVang = flagNgai2;
            game.luoi[ndDoiThu.x1][ndDoiThu.y1] = OCo();

            // Danh gia trang thai ban co sau 2 nuoc di
            diemSau = BoPhanPhanTich::DanhGiaTheTran(game.luoi, game.slXamLuoc, game.slPhongThu);

            // Hoan tac nuoc di cua doi thu
            game.luoi[ndDoiThu.x1][ndDoiThu.y1] = game.luoi[ndDoiThu.x2][ndDoiThu.y2];
            game.luoi[ndDoiThu.x1][ndDoiThu.y1].laGoc = false;
            game.luoi[ndDoiThu.x1][ndDoiThu.y1].laNgaiVang = false;
            game.luoi[ndDoiThu.x2][ndDoiThu.y2] = quanTam2;
        }
        else {
            // Doi thu het nuoc di: trang thai rat co loi cho bot
            diemSau = (pheCuaBot == PHONG_THU) ? 9999.0f : -9999.0f;
        }

        // Hoan tac nuoc di cua bot o tang 1
        game.luoi[nd.x1][nd.y1] = game.luoi[nd.x2][nd.y2];
        game.luoi[nd.x1][nd.y1].laGoc = false;
        game.luoi[nd.x1][nd.y1].laNgaiVang = false;
        game.luoi[nd.x2][nd.y2] = quanTam;

        // Chon nuoc di co diem sau 2 tang tot nhat
        if (pheCuaBot == PHONG_THU && diemSau > best) { best = diemSau; bestMove = nd; }
        if (pheCuaBot == XAM_LUOC && diemSau < best) { best = diemSau; bestMove = nd; }
    }

    return bestMove;
}