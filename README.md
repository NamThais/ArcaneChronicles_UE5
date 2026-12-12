# ARCANE CHRONICLES — Unreal Engine 5.5

**v0.1.0 — Combat Foundation / Mage prototype**  
Mã nguồn C++ cho game Third-Person Action RPG theo tài liệu thiết kế Elyndor. Đây là project nguồn để build trong Unreal Editor, chưa phải game hoàn chỉnh hay bản executable.

## 1. Mở project trên Windows

Yêu cầu: Unreal Engine **5.5**, Visual Studio 2022 (workload **Game development with C++**, MSVC và Windows SDK). Dùng UE phiên bản khác có thể cần điều chỉnh API/Target và regenerate project files.

1. Giải nén ZIP vào đường dẫn ngắn, ví dụ `D:\Games\ArcaneChronicles`.
2. Nhấp đúp `ArcaneChronicles.uproject`. Khi UE yêu cầu build module, chọn **Yes**. Nếu chưa liên kết Unreal, nhấp phải file `.uproject` > Switch Unreal Engine version > chọn 5.5; sau đó Generate Visual Studio project files.
3. Cách thay thế: chạy `BuildAndOpen.bat` (mặc định tìm `C:\Program Files\Epic Games\UE_5.5`). Có thể chạy `BuildAndOpen.bat "D:\Epic Games\UE_5.5"` nếu cài ở vị trí khác.
4. Tạo map thử nghiệm: trong Unreal Editor lưu map đang sửa nếu có, rồi dùng **File > Execute Python Script**, chọn `Tools/CreateArenaMap.py`. Script tạo/lấy lại `/Game/Maps/L_ArcaneArena` mà không ghi đè map đã có. Nếu menu Python không hiện, bật Python Editor Script Plugin và Editor Scripting Utilities rồi restart.
5. Hoặc tự tạo **File > New Level > Empty Level**, Save As `Content/Maps/L_ArcaneArena`. Đây là map rỗng; GameMode C++ sẽ sinh sàn, tường, ánh sáng, cột, quái và boss khi Play. Không cần kéo Player hay quái vào map thủ công.
6. Trong **Edit > Project Settings > Maps & Modes**: Default GameMode = `ArcaneGameMode`, Editor Startup Map và Game Default Map = `L_ArcaneArena`. Trong **World Settings**, GameMode Override = None hoặc ArcaneGameMode. Nếu package game, thay map `/Engine/Maps/Entry` trong Project Settings > Packaging > List of maps to include in a packaged build bằng `L_ArcaneArena`.
7. Nhấn **Play** (Selected Viewport, không phải Simulate). Click vào viewport để nhận input. Nên thử ở 1280×720 trở lên.

> Chưa có `.umap`/`.uasset` tùy chỉnh đóng sẵn vì môi trường tạo mã nguồn không có Unreal Editor. `CreateArenaMap.py` được cung cấp để sinh map hợp lệ trong Editor. Map Entry là fallback trong cấu hình ban đầu, không phải map hoàn chỉnh. Arena chỉ xuất hiện ở runtime, do đó viewport edit của map rỗng chưa hiển thị các vật thể. Khi dùng world tự thiết kế, tạo Blueprint kế thừa ArcaneGameMode và tắt `bBuildDemoArena`.

## 2. Điều khiển

| Phím | Chức năng |
|---|---|
| W A S D | Di chuyển theo hướng camera |
| Chuột | Xoay camera |
| Ctrl / Shift | Đi bộ / chạy nhanh tiêu hao Stamina |
| Space | Nhảy / Double Jump |
| Left Alt | Dodge / Air Dash (có thời gian bất tử ngắn) |
| C | Đổi góc nhìn thứ ba / thứ nhất |
| Mouse Wheel | Zoom camera |
| Tab | Lock-on / bỏ lock-on |
| Giữ chuột trái | Bắn Arcane Bolt, không mất MP |
| Q | Elemental Orb — projectile |
| E | Arcane Wave — projectile xuyên mục tiêu |
| R | Elemental Domain — vùng sát thương theo thời gian |
| F | Arcane Burst — AoE quanh người, mất 60 Arcane Power |
| 1–9 | Fire, Ice, Wooden, Water, Lightning, Wind, Earth, Light, Darkness |
| U | Cường hóa Staff: 8 Monster Cores + 20 Gold, tối đa +10 |
| J / K / L | Cộng 1 điểm INT / VIT / WIS |
| F5 / F9 | Save / Load tiến trình nhân vật |

## 3. Gameplay đã viết

- Third-person camera có spring arm, collision, lag, zoom, lock-on; góc nhìn thứ nhất; điều chỉnh camera khi lock boss.
- Mage có MP, Stamina, Arcane Power (riêng MP). MP hồi theo WIS; đánh trúng tích Arcane Power và Mastery XP.
- 9 nguyên tố × 4 slot = 36 cấu hình kỹ năng. Q/E/R/F tương ứng 4 hành vi chung; các tên kỹ năng lấy từ brief khi có, bổ sung tên cho 6 nguyên tố còn lại. Ví dụ Chain Lightning hiện dùng hành vi Wave, chưa có thuật toán nối sét giữa mục tiêu; Meteor Fall hiện là Domain, Infernal Dragon là Burst, chưa có model/animation rồng.
- Bảng 120 phản ứng lấy nguyên văn tên tiếng Anh từ tài liệu và bản song ngữ trong CSV. Mỗi mục tiêu giữ aura 7 giây, tính từ nguyên tố mới nhất. Hai nguyên tố khác nhau kích hoạt phản ứng x1.25 sát thương, vẫn giữ aura; thêm nguyên tố thứ ba kích hoạt x1.7 và xóa aura. Lặp lại nguyên tố đã có không kích hoạt hoặc kéo dài aura. Phản ứng không phụ thuộc thứ tự. Fire trong phản ứng gây burn 3 giây, Ice làm chậm, Lightning stagger; các cặp/bộ ba khác nhận hệ số sát thương nhưng chưa có hiệu ứng đặc trưng riêng. Mọi hệ số là thông số prototype đề xuất, chưa cân bằng qua playtest.
- Công thức sát thương chung: (Base + ATK/MATK × Scaling) × 100/(100 + max(DEF/MDEF − PEN, 0)) × (1 − RES) × (1 + Elemental Bonus) × hệ số CRIT × hệ số Reaction. RES và phần trăm được clamp. TECH chỉ là điều kiện trang bị, không trực tiếp cộng damage.
- XP, Level, Gold, Monster Cores, Attribute Points, TECH, Mastery XP, equip gate và enhancement. Level up +3 điểm thuộc tính, +1 TECH. Mỗi lần cường hóa +10% ATK/MATK cơ bản vũ khí. Các chỉ số chưa có trong công thức giai đoạn này (ACC/EVA, Tenacity, Break, Life Steal, v.v.) để dành cho giai đoạn mở rộng.
- Arena hình học 100m × 100m: 5 quái, có mẫu Elite; quái dò tầm nhìn, tuần tra, truy đuổi, báo hiệu đòn, đánh, leash, chết, thưởng và respawn nếu người chơi không đứng ngay sát điểm sinh. Movement trực tiếp trong arena, chưa tích hợp NavMesh/Behavior Tree.
- Boss thử nghiệm Ignis: một đòn AoE biến đổi ở ngưỡng 50% HP, có hai phase, telegraph, phần thưởng. Không phải bộ 5 kỹ năng hoặc trận boss hoàn chỉnh.
- HUD Canvas: HP, MP, Stamina, Arcane Power, XP, kỹ năng, cooldown, chi phí, TECH, vàng, nguyên liệu, thông báo, mục tiêu lock-on và thanh HP boss khi lock. Chưa có UMG inventory/menu hoàn chỉnh.
- SaveGame lưu level, XP, vàng, cores, thuộc tính, weapon, mastery và nguyên tố. Load hồi nhân vật tại checkpoint; không lưu vị trí chính xác, quái đã chết hoặc quest. Single-player, chưa replicate multiplayer.

## 4. Cấu trúc code

```text
ArcaneChronicles.uproject
BuildAndOpen.bat
Config/
  DefaultEngine.ini
  DefaultInput.ini
  DefaultGame.ini
Source/
  ArcaneChronicles.Target.cs
  ArcaneChroniclesEditor.Target.cs
  ArcaneChronicles/
    Public/
      ArcaneTypes.h             # enum, struct dữ liệu
      ArcaneRules.h             # tính chỉ số, damage, reaction lookup
      ArcaneStatsComponent.h    # HP, MP, aura, status, XP, weapon
      ArcaneSkillSet.h          # Data Asset override skill/VFX/audio
      ArcaneCombatComponent.h   # cast, cooldown, lock-on
      ArcaneSpell.h             # projectile, wave, domain, burst
      ArcaneCharacter.h         # movement, input, camera, save
      ArcaneEnemy.h             # monster FSM + boss subclass
      ArcaneGameMode.h          # runtime test arena
      ArcaneHUD.h               # debug/prototype HUD
      ArcaneSaveGame.h          # player progression serialization
    Private/
      *.cpp
      ArcaneReactionTable.inl   # 120 combinations
      Tests/ArcaneRulesTests.cpp
Tools/
  CreateArenaMap.py
  ElementalReactions.csv
  VerifySource.py
Design/
  OriginalDesign_Unity.md      # tài liệu gốc, không phải C# code
```

## 5. Gắn model, animation và Niagara

Trong Content Browser, tạo Blueprint kế thừa `ArcaneCharacter` và set Skeletal Mesh, Anim Blueprint, skeleton; hình học nhân vật sẽ ẩn nếu gắn mesh trước BeginPlay. Model trượng riêng cần gắn socket trên skeleton. Tạo Blueprint kế thừa `ArcaneGameMode` và chọn Blueprint nhân vật ở Default Pawn Class; đặt làm GameMode của map.

Tạo Data Asset kiểu `ArcaneSkillSet`; thêm Entries theo Element + Slot (−1 cho Basic, 0–3 cho Q/E/R/F). Có thể override dữ liệu damage, cost, range, cooldown, animation montage, Niagara Cast/Travel/Impact, cast/impact audio. Gán Data Asset cho component Combat trên Blueprint nhân vật. Gán camera-shake class vào `UltimateShake` nếu cần. VFX travel Niagara được gắn với actor phép, impact được phát tại vị trí va chạm hoặc mục tiêu. Tương lai cần AnimNotify và cast windup để đồng bộ animation chính xác: prototype hiện phóng phép ngay khi nhấn nút.

VFX hiện dùng hình học/point light dự phòng và các hook Niagara; không có Niagara System hay material AAA thực tế đóng kèm. Khi hoàn thiện, dùng Niagara emitter nhiều lớp (core, shape/runes, sparks, energy, impact, atmosphere), Material Instance emissive/Fresnel/distortion và Post Process. Không xem hình học dự phòng là model final.

## 6. Kiểm thử

Đã chạy ngoài Unreal: `python Tools/VerifySource.py` — PASS kiểm tra cấu hình JSON, 120 mask/tên reaction khớp CSV, đủ 36 tên kỹ năng, include và thứ tự generated header. Đây **không phải** build C++/UHT hay gameplay test.

Sau khi build trong Editor:

- Tools/Session Frontend > Automation (tên menu có thể khác theo phiên bản), tìm `ArcaneChronicles.Rules`, chạy `ReactionCoverage` và `DamageAndSkills`.
- Chạy PIE: di chuyển, camera, collision, lock-on, đánh thường.
- Lock một quái có HP đủ lớn; lần lượt đổi Fire, Ice, Lightning và bắn trong 7 giây để xem `Thermal Shock` rồi `Elemental Cataclysm`.
- Dùng Q/E/R/F; kiểm tra MP, Arcane Power, cooldown khi đổi nguyên tố; F không cast nếu chưa đủ 60 AP.
- Dùng Alt né đòn telegraph; kiểm tra Stamina và thời gian bất tử.
- Hạ quái, thấy EXP/vàng/core; rời vùng respawn; thử U khi đủ 8 core và 20 gold. MATK phải tăng khi cường hóa.
- Farm lên level, thử J/K/L, F5, thay đổi tiến trình, F9. Kiểm tra hồi sinh khi HP = 0.
- Tiến tới Ignis, lock-on, hạ xuống 50% HP và quan sát phase 2.
- Kiểm tra Output Log, collision, FPS, compile warnings. Chỉ xác nhận pass khi chạy được trong Editor.

## 7. Phạm vi và roadmap

| Giai đoạn thiết kế gốc | Trạng thái v0.1 |
|---|---|
| Foundation | Mã runtime arena, character, camera, basic combat và AI đã viết; chưa build/PIE, chưa có animation thực tế |
| Magic system | 9 nguyên tố, 120 phản ứng tên/lookup, 36 cấu hình và 4 loại hành vi chung đã viết; chưa có 36 hành vi độc lập |
| Epic VFX | Hook Niagara/audio/montage + hiệu ứng hình học kiểm thử; VFX AAA chưa tạo |
| Classes | Mage prototype; enum/data class Fighter, Assassin, Swordsman, Archer; chưa có combo/skills/animation riêng của 4 class |
| Enemies and bosses | AI arena + Ignis mẫu; chưa có đủ loài, NavMesh, pooling, Cryon/Aetherion |
| World/UI | Runtime arena + HUD + save progression; chưa có 4 khu vực, NPC, quest, dungeon, inventory/equipment UI hoặc Fast Travel |
| Polish | Chưa kiểm thử FPS, chưa balance, chưa tích hợp animation/audio/model final |

Lựa chọn kỹ thuật: UE 5.5 + C++ Actor Components/Data Assets + Enhanced Input + Niagara hooks. Tách gameplay khỏi asset; chưa dùng GAS trong prototype này để giảm phụ thuộc thiết lập asset. Có thể chuyển Ability/Attribute sang Gameplay Ability System ở giai đoạn mở rộng. Phase 2 của tài liệu gốc ghi 7 Elements nhưng mục 4 định nghĩa 9, nên project chọn 9 theo bảng đầy đủ. Tất cả công thức, phím bổ sung, cost và reward chưa được chốt trong brief là giá trị prototype.
