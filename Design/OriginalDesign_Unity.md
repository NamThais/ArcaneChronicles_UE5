# PROJECT: ARCANE CHRONICLES – EPIC FANTASY 3D MAGIC RPG

Bạn là một Senior Unity Game Developer, Game Designer, Technical Artist và VFX Artist chuyên phát triển các tựa game 3D Epic Fantasy RPG chất lượng cao.

Nhiệm vụ của bạn là xây dựng một tựa game **3D Open-World / Semi-Open-World Epic Fantasy Action RPG hoàn chỉnh trong Unity**.

Đặc biệt chú trọng:

- Gameplay và cốt truyện có chiều sâu. Lấy cảm hứng từ Elden Ring: nhân vật chính phiêu lưu, khám phá thế giới rộng lớn, tìm hiểu những bí mật cổ đại và đối đầu với các thực thể quyền năng.
- Hệ thống ma pháp đa nguyên tố. Có hệ thống phản ứng các nguyên tố với nhau.
- Combat tốc độ cao, mãn nhãn, theo phong cách Third-Person Action RPG.
- Visual Effects (VFX) hoành tráng, shader ánh lung linh.
- Animation 3D mượt mà, chuyển động tự nhiên.
- Lighting, Shader và Particle Effects chất lượng cao.
- Giao diện mang phong cách Fantasy RPG chuyên nghiệp.
- Hệ thống class nhân vật đa dạng: đấu sĩ, sát thủ, pháp sư, kiếm sĩ, cung thủ,...
- Hệ thống vũ khí đa dạng, phân chia nhiều cấp độ: Common, Uncommon, Rare, Epic, Legendary, Mythical,...
- Hệ thống chỉ số nhân vật, vũ khí, có thể tăng cấp. Cường hóa chất lượng vũ khí.
- Có hệ thống farm quái lên LV để nâng chỉ số

**KHÔNG tạo một project chỉ có hình ảnh minh họa hoặc các hiệu ứng trình diễn. Phải tạo một game thực sự có thể chơi được.**

---


## MỤC LỤC

1. [Game Concept](#1-game-concept)
2. [Camera và Đồ Họa](#2-camera-và-đồ-họa)
3. [Character & Weapon Progression](#3-character--weapon-progression--hệ-thống-chỉ-số-nhân-vật-và-vũ-khí)
4. [Hệ Thống Nguyên Tố Ma Pháp](#4-hệ-thống-nguyên-tố-ma-pháp)
5. [Hệ Thống Combat](#5-hệ-thống-combat)
6. [Yêu Cầu VFX](#6-yêu-cầu-vfx--ưu-tiên-cao-nhất)
7. [Monster System – Hệ Thống Quái Vật](#7-monster-system--hệ-thống-quái-vật)
8. [Boss Battle](#8-boss-battle)
9. [World Design](#9-world-design)
10. [UI/UX](#10-uiux)
11. [Audio](#11-audio)
12. [Kiến Trúc Code](#12-kiến-trúc-code)
13. [Unity Editor và MCP](#13-unity-editor-và-mcp)
14. [Quy Trình Triển Khai](#14-quy-trình-triển-khai)
15. [Yêu Cầu Kiểm Tra](#15-yêu-cầu-kiểm-tra)
16. [Quy Tắc Làm Việc](#16-quy-tắc-làm-việc)

---


# 1. GAME CONCEPT

Tên game: ARCANE CHRONICLES

Thể loại:

- 3D Third-Person Action RPG.
- Epic Fantasy.
- Magic Combat.
- Open-World / Semi-Open-World Exploration.
- Dungeon Exploration.
- Boss Battle.

Bối cảnh:

Thế giới Elyndor từng được bảo vệ bởi các nguyên tố cổ đại. Sau sự kiện Astral Cataclysm, nguồn ma lực bị phá vỡ, các vùng đất bị tha hóa và những Ancient Titans bắt đầu thức tỉnh.

Người chơi vào vai một Arcane Mage có khả năng hấp thụ và điều khiển sức mạnh của các nguyên tố.

Nhiệm vụ là khám phá thế giới, chiến đấu với quái vật, thu thập ma thạch và đánh bại những thực thể cổ đại.

Thế giới cần có:

- Các vùng đất rộng lớn có thể tự do khám phá.
- Rừng ma thuật, núi lửa, vùng băng giá, sa mạc và những tàn tích cổ đại.
- Thành phố, làng mạc, đền thờ và dungeon.
- Hang động bí mật và khu vực ẩn.
- Các công trình kiến trúc Fantasy có quy mô lớn.
- Những địa điểm có thể tương tác và khám phá.
- NPC có hội thoại, nhiệm vụ và cốt truyện riêng.
- Hệ thống Fast Travel giữa các địa điểm đã khám phá.
- Chu kỳ ngày và đêm.
- Thời tiết và môi trường thay đổi theo từng khu vực.

Thiết kế thế giới theo hướng Semi-Open-World nếu giới hạn phần cứng hoặc quy mô project không cho phép triển khai Open-World hoàn chỉnh.

---

# 2. CAMERA VÀ ĐỒ HỌA

**Thiết kế game 3D Third-Person Perspective (TPS), không sử dụng Side-scrolling hoặc Top-down làm góc nhìn chính.**

## 2.1. Camera

- Camera đặt phía sau nhân vật.
- Camera có thể xoay tự do bằng chuột.
- Có thể thay đổi gốc nhìn từ gốc nhìn thứ 3 sang gốc nhìn thứ nhất
- Camera follow nhân vật mượt mà.
- Hỗ trợ camera zoom in / zoom out.
- Camera collision để tránh xuyên tường và vật thể.
- Camera lock-on mục tiêu khi chiến đấu.
- Camera tự động điều chỉnh khoảng cách khi chiến đấu với boss.
- Camera shake khi tung kỹ năng mạnh.
- Cinematic zoom khi xuất hiện boss.
- Camera có thể chuyển đổi giữa exploration mode và combat mode.
- Hỗ trợ góc nhìn linh hoạt khi khám phá và chiến đấu.

## 2.2. Player Movement

Nhân vật phải di chuyển hoàn toàn trong môi trường 3D.

Các chuyển động:

- Walk.
- Run.
- Sprint.
- Jump.
- Double Jump (nếu class hoặc kỹ năng hỗ trợ).
- Dodge Roll.
- Dash.
- Air Dash.
- Fall.
- Landing.
- Swimming nếu môi trường hỗ trợ.
- Climbing nếu địa hình hỗ trợ.

Hỗ trợ di chuyển theo hướng camera và điều khiển WASD.

## 2.3. Đồ họa và môi trường

Phong cách hình ảnh:

- Dark Fantasy kết hợp High Fantasy.
- Magical atmosphere.
- Glowing runes.
- Ancient temples.
- Floating crystals.
- Arcane architecture.
- Môi trường có ánh sáng ma thuật.
- Terrain 3D có độ cao và chiều sâu.
- Environment có nhiều lớp địa hình.
- Vegetation, cây cối, đá, thác nước và các công trình 3D.
- Skybox và volumetric-inspired atmosphere.

Bảng màu:

- Arcane Blue.
- Mystic Purple.
- Crimson Red.
- Emerald Green.
- Golden Light.

Yêu cầu:

- Không gian 3D thực sự, không sử dụng background 2D giả lập chiều sâu.
- Environment có thể khám phá và tương tác.
- Ánh sáng thống nhất giữa nhân vật, môi trường và VFX.
- Sử dụng Level of Detail (LOD), Occlusion Culling và GPU Instancing khi thích hợp.
- Tối ưu hiệu năng cho môi trường rộng.

---

---

# 3. CHARACTER & WEAPON PROGRESSION – HỆ THỐNG CHỈ SỐ NHÂN VẬT VÀ VŨ KHÍ

Mỗi nhân vật sở hữu các chỉ số cơ bản, chỉ số chiến đấu và chỉ số phụ trợ. Tổng chỉ số nhân vật được tính từ cấp độ, class, phân bổ điểm thuộc tính, trang bị, vũ khí và hiệu ứng cường hóa.

### 3.1.1. Primary Attributes – Thuộc tính cơ bản

| Chỉ số | Tên tiếng Việt | Tác dụng                                                 |
| ------ | -------------- | -------------------------------------------------------- |
| STR    | Sức Mạnh       | Tăng sát thương vật lý và hiệu quả vũ khí thiên sức mạnh |
| AGI    | Nhanh Nhẹn     | Tăng tốc độ đánh, tốc độ di chuyển và khả năng né tránh  |
| INT    | Trí Tuệ        | Tăng sức mạnh ma pháp và sát thương nguyên tố            |
| VIT    | Thể Chất       | Tăng HP tối đa và khả năng chống chịu                    |
| DEX    | Khéo Léo       | Tăng độ chính xác, hiệu quả vũ khí linh hoạt             |
| WIS    | Tinh Thần      | Tăng MP tối đa và khả năng hồi phục năng lượng           |

Các thuộc tính cơ bản có thể được tăng thông qua:

- Tăng cấp nhân vật.
- Phân bổ điểm thuộc tính.
- Trang bị và phụ kiện.
- Nội tại class.
- Hiệu ứng cường hóa.

### 3.1.2. Weapon Technique – Cấp Kỹ Thuật Vũ Khí

Weapon Technique (TECH) là chỉ số cấp độ kỹ thuật của nhân vật, quyết định khả năng sử dụng và trang bị các loại vũ khí có yêu cầu kỹ thuật nhất định.

Mỗi vũ khí sẽ có một mức **Required TECH**. Nhân vật chỉ có thể trang bị và sử dụng vũ khí khi TECH Level hiện tại đạt hoặc vượt mức yêu cầu.

| Chỉ số | Tên tiếng Việt | Tác dụng |
| ------ | -------------- | -------- |
| TECH   | Kỹ Thuật       | Quyết định cấp độ vũ khí mà nhân vật có thể sử dụng |

### Quy tắc sử dụng vũ khí

- Nếu TECH Level của nhân vật thấp hơn Required TECH, nhân vật không thể trang bị vũ khí.
- Nếu TECH Level đạt hoặc cao hơn Required TECH, nhân vật có thể sử dụng vũ khí bình thường.
- TECH là điều kiện sử dụng vũ khí, không trực tiếp làm tăng sát thương.
- TECH có thể được phát triển thông qua hệ thống tiến trình nhân vật hoặc các cơ chế nâng cấp được thiết kế trong game.

### Ví dụ yêu cầu TECH của vũ khí

| Vũ khí | Required TECH | Required Level |
| ------ | ------------- | -------------- |
| Iron Dagger – Đoản Đao Sắt | 5 | 1 |
| Steel Sword – Kiếm Thép | 10 | 5 |
| Dual Shadow Blades – Song Đao Bóng Tối | 15 | 15 |
| Dragon Slayer – Kiếm Diệt Long | 25 | 30 |
| Mythic Greatsword – Đại Kiếm Thần Thoại | 40 | 60 |

*Các mức yêu cầu trên là giá trị minh họa và có thể được điều chỉnh trong quá trình cân bằng game.*

### Weapon Mastery – Thành Thạo Vũ Khí

Weapon Mastery là hệ thống thành thạo riêng cho từng loại vũ khí. Đây là hệ thống độc lập với TECH.

- Mỗi loại vũ khí có cấp Mastery riêng.
- Nhân vật tăng Mastery bằng cách sử dụng loại vũ khí tương ứng.
- Mastery có thể mở khóa combo, kỹ năng vũ khí, hiệu ứng tấn công và nội tại riêng.
- TECH quyết định **có thể sử dụng vũ khí hay không**; Mastery quyết định **mức độ thành thạo khi sử dụng vũ khí**.

### Điều kiện trang bị vũ khí

Một vũ khí có thể có các điều kiện trang bị sau:

1. **Required TECH:** Cấp kỹ thuật tối thiểu.
2. **Required Level:** Cấp độ nhân vật tối thiểu.
3. **Required Class:** Class được phép sử dụng vũ khí, nếu có giới hạn class.

Nhân vật phải đáp ứng tất cả điều kiện được đặt ra cho vũ khí mới có thể trang bị.

### 3.1.3. Core Combat Stats – Chỉ số chiến đấu

| Chỉ số | Tên tiếng Việt   | Tác dụng                         |
| ------ | ---------------- | -------------------------------- |
| HP     | Sinh Lực         | Lượng máu tối đa                 |
| MP     | Ma Lực           | Năng lượng sử dụng kỹ năng       |
| ATK    | Công Kích        | Sát thương tấn công cơ bản       |
| MATK   | Ma pháp          | Sức mạnh tấn công ma pháp        |
| DEF    | Phòng Ngự        | Giảm sát thương vật lý nhận vào  |
| MDEF   | Kháng Ma pháp    | Giảm sát thương ma pháp nhận vào |
| SPD    | Tốc Độ           | Ảnh hưởng đến tốc độ hành động   |
| ASPD   | Tốc Độ Đánh      | Tốc độ thực hiện đòn đánh        |
| MS     | Tốc Độ Di Chuyển | Tốc độ di chuyển nhân vật        |
| ACC    | Chính Xác        | Khả năng đánh trúng mục tiêu     |
| EVA    | Né Tránh         | Khả năng tránh đòn tấn công      |
| PEN    | Xuyên Giáp       | Bỏ qua một phần DEF của mục tiêu |

### 3.1.4. Advanced Combat Stats – Chỉ số nâng cao

| Chỉ số            | Tên tiếng Việt      | Tác dụng                                      |
| ----------------- | ------------------- | --------------------------------------------- |
| CRIT Rate         | Tỷ Lệ Chí Mạng      | Xác suất gây sát thương chí mạng              |
| CRIT DMG          | Sát Thương Chí Mạng | Hệ số sát thương khi chí mạng                 |
| CDR               | Giảm Hồi Chiêu      | Giảm thời gian hồi kỹ năng                    |
| Life Steal        | Hút máu             | Hồi HP theo sát thương gây ra                 |
| MP Regen          | Hồi Ma Lực          | Khả năng hồi MP                               |
| HP Regen          | Hồi Sinh Lực        | Khả năng hồi HP                               |
| Tenacity          | Kháng hiệu ứng      | Giảm thời gian chịu một số hiệu ứng khống chế |
| Break             | Phá Vỡ              | Tăng khả năng làm suy yếu Break Gauge         |
| Status Effect RES | Kháng Trạng Thái    | Giảm hiệu quả một số trạng thái bất lợi       |

### 3.1.5. Elemental Stats – Chỉ số nguyên tố

Hệ thống nguyên tố gồm 9 thuộc tính:

| Chỉ số        | Tên               | Tác dụng                         |
| ------------- | ----------------- | -------------------------------- |
| Fire DMG      | Sát Thương Hỏa    | Tăng sát thương nguyên tố Hỏa    |
| Ice DMG       | Sát Thương Băng   | Tăng sát thương nguyên tố Băng   |
| Wooden DMG    | Sát Thương Mộc    | Tăng sát thương nguyên tố Mộc    |
| Water DMG     | Sát Thương Thủy   | Tăng sát thương nguyên tố Thủy   |
| Lightning DMG | Sát Thương Lôi    | Tăng sát thương nguyên tố Lôi    |
| Wind DMG      | Sát Thương Phong  | Tăng sát thương nguyên tố Phong  |
| Earth DMG     | Sát Thương Thổ    | Tăng sát thương nguyên tố Thổ    |
| Light DMG     | Sát Thương Quang  | Tăng sát thương nguyên tố Quang  |
| Darkness DMG  | Sát Thương Hắc Ám | Tăng sát thương nguyên tố Hắc Ám |

Ngoài sát thương nguyên tố, nhân vật có thêm các chỉ số kháng nguyên tố:

- Fire RES
- Ice RES
- Wooden RES
- Water RES
- Lightning RES
- Wind RES
- Earth RES
- Light RES
- Darkness RES

Các chỉ số kháng giúp giảm sát thương nhận vào từ nguyên tố tương ứng.

## 3.2. CLASS RESOURCE – TÀI NGUYÊN ĐẶC TRƯNG CỦA CLASS

Mỗi class có một tài nguyên chiến đấu riêng, không dùng chung với MP.

| Class              | Tài nguyên | Tên tiếng Anh | Cơ chế                                            |
| ------------------ | ---------- | ------------- | ------------------------------------------------- |
| Fighter – Đấu Sĩ   | Hưng Phấn  | Battle Spirit | Tích lũy qua tấn công, phản công và phá phòng thủ |
| Assassin – Sát Thủ | Nổ ảnh     | Shadow Energy | Tích lũy qua combo, né tránh và kỹ năng           |
| Mage – Pháp Sư     | Ma Lực     | Arcane Power  | Tích lũy hoặc tiêu hao để cường hóa ma pháp       |
| Archer – Cung Thủ  | Tập Trung  | Focus         | Tích lũy qua ngắm bắn và các đòn đánh chính xác   |

Tài nguyên class được sử dụng để kích hoạt kỹ năng đặc biệt, trạng thái cường hóa và Ultimate.

## 3.3. WEAPON STAT SYSTEM – HỆ THỐNG CHỈ SỐ VŨ KHÍ

Mỗi vũ khí có bộ chỉ số riêng, quyết định sức mạnh, tốc độ và phong cách chiến đấu.

### 3.3.1. Weapon Base Stats – Chỉ số cơ bản

| Chỉ số        | Tên tiếng Việt   | Tác dụng                                          |
| ------------- | ---------------- | ------------------------------------------------- |
| Weapon ATK    | Công Kích Vũ Khí | Sát thương vật lý cơ bản của vũ khí               |
| Weapon MATK   | Ma Công Vũ Khí   | Sức mạnh ma pháp của vũ khí                       |
| Attack Speed  | Tốc Độ Đánh      | Tốc độ thực hiện đòn đánh                         |
| Attack Range  | Tầm Đánh         | Khoảng cách tấn công hiệu quả                     |
| Weapon Weight | Trọng Lượng      | Có thể ảnh hưởng đến tốc độ hoặc khả năng cơ động |

### 3.3.2. Weapon Secondary Stats – Chỉ số phụ

Vũ khí có thể sở hữu các chỉ số phụ:

- STR Bonus: Cộng Sức Mạnh.
- AGI Bonus: Cộng Nhanh Nhẹn.
- INT Bonus: Cộng Trí Tuệ.
- CRIT Rate: Tăng tỷ lệ chí mạng.
- CRIT DMG: Tăng sát thương chí mạng.
- PEN: Tăng xuyên giáp.
- Break: Tăng khả năng phá phòng thủ.
- Elemental DMG: Tăng sát thương nguyên tố.
- Life Steal: Hút sinh lực.
- CDR: Giảm hồi chiêu.

### 3.3.3. Weapon Types – Phân loại vũ khí

| Loại vũ khí             | Đặc điểm        | Chỉ số thiên hướng |
| ----------------------- | --------------- | ------------------ |
| Sword – Kiếm            | Cân bằng        | ATK, ASPD          |
| Greatsword – Đại Kiếm   | Đòn đánh mạnh   | ATK, Break         |
| Dual Daggers – Song Đao | Đánh nhanh      | ASPD, CRIT         |
| Spear – Thương          | Tầm đánh xa     | ATK, Range         |
| Axe – Rìu               | Sát thương cao  | ATK, PEN           |
| Hammer – Chùy           | Phá phòng thủ   | ATK, Break         |
| Bow – Cung              | Tấn công tầm xa | ACC, CRIT          |
| Staff – Trượng          | Ma pháp         | MATK, INT          |
| Wand – Đũa Phép         | Thi triển nhanh | MATK, CDR          |
| Dagger – Đoản Đao       | Linh hoạt       | AGI, CRIT          |

## 3.4. WEAPON ELEMENT SYSTEM – NGUYÊN TỐ VŨ KHÍ

Vũ khí có thể mang một nguyên tố chính hoặc được cường hóa bằng nguyên tố.

Ví dụ:

| Vũ khí         | Nguyên tố | Hiệu ứng                    |
| -------------- | --------- | --------------------------- |
| Flame Sword    | Hỏa       | Tăng sát thương Hỏa         |
| Frost Blade    | Băng      | Tăng sát thương Băng        |
| Thunder Dagger | Lôi       | Tăng sát thương Lôi         |
| Wind Spear     | Phong     | Tăng sát thương Phong       |
| Earth Hammer   | Thổ       | Tăng khả năng phá phòng thủ |
| Shadow Dagger  | Hắc Ám    | Tăng sát thương Hắc Ám      |

Mỗi vũ khí có thể có:

- Elemental ATK: Sát thương nguyên tố cộng thêm.
- Elemental Mastery: Hiệu quả tương tác nguyên tố.
- Elemental Penetration: Xuyên kháng nguyên tố.
- Elemental Effect Bonus: Tăng hiệu quả trạng thái nguyên tố.

## 3.5. EQUIPMENT SYSTEM – HỆ THỐNG TRANG BỊ

Các vị trí trang bị của nhân vật:

| Vị trí    | Trang bị         | Chỉ số chính       |
| --------- | ---------------- | ------------------ |
| Head      | Mũ               | DEF, HP            |
| Chest     | Giáp Ngực        | DEF, HP, VIT       |
| Legs      | Giáp Chân        | DEF, EVA           |
| Gloves    | Găng Tay         | ATK, ASPD          |
| Boots     | Giày             | MS, EVA            |
| Main Hand | Vũ Khí Chính     | ATK, MATK          |
| Off Hand  | Vũ Khí Phụ/Khiên | DEF, ATK           |
| Necklace  | Dây Chuyền       | HP, MP, thuộc tính |
| Ring 1    | Nhẫn 1           | Chỉ số phụ         |
| Ring 2    | Nhẫn 2           | Chỉ số phụ         |
| Earrings  | Hoa Tai          | Chỉ số phụ         |

## 3.6. WEAPON RARITY – ĐỘ HIẾM VŨ KHÍ

Đề xuất 6 cấp độ hiếm:

| Độ hiếm   | Tên          | Đặc điểm                                     |
| --------- | ------------ | -------------------------------------------- |
| Common    | Phổ Thông    | Chỉ số cơ bản                                |
| Uncommon  | Không Thường | Có chỉ số phụ                                |
| Rare      | Hiếm         | Có nhiều chỉ số phụ hơn                      |
| Epic      | Sử Thi       | Chỉ số cao và hiệu ứng đặc biệt              |
| Legendary | Huyền Thoại  | Có nội tại riêng                             |
| Mythic    | Thần Thoại   | Sở hữu cơ chế đặc biệt và hiệu ứng độc quyền |

Độ hiếm quyết định giới hạn chỉ số và số lượng thuộc tính phụ có thể xuất hiện, không nên chỉ quyết định sức mạnh tuyệt đối.

## 3.7. WEAPON ENHANCEMENT – NÂNG CẤP VŨ KHÍ

Vũ khí có thể được phát triển thông qua:

- Level: Nâng cấp chỉ số cơ bản. 
- Enhancement: Cường hóa cấp vũ khí.
- Refinement: Tinh luyện chỉ số.
- Enchantment: Phù phép thuộc tính.
- Awakening: Thức tỉnh nội tại.
- Elemental Infusion: Truyền nguyên tố.
- Weapon Evolution: Tiến hóa vũ khí.

Mỗi phương thức nâng cấp có vai trò riêng để tránh trùng lặp.

## 3.8. STAT CALCULATION – CÁCH TÍNH CHỈ SỐ

Tổng chỉ số nhân vật được tính từ nhiều nguồn:

Total Stat = Base Stat + Attribute Bonus + Equipment Bonus + Weapon Bonus + Buff Bonus

Ví dụ:

- ATK nhân vật: 100
- ATK từ thuộc tính: 30
- ATK từ vũ khí: 150
- ATK từ trang bị: 40
- ATK từ hiệu ứng: 20

Tổng ATK = 340.

Sát thương cuối cùng cần được tính qua các bước:

1. Xác định sát thương cơ bản.
2. Áp dụng hệ số kỹ năng.
3. Tính hiệu quả DEF hoặc MDEF.
4. Áp dụng sát thương nguyên tố và kháng nguyên tố.
5. Kiểm tra chí mạng.
6. Áp dụng hiệu ứng tăng hoặc giảm sát thương.

Công thức cụ thể cần được cân bằng trong quá trình phát triển game.

## 3.9. CHARACTER STATUS UI – GIAO DIỆN CHỈ SỐ

Giao diện nhân vật nên chia thành 4 tab:

- Overview: Thông tin tổng quan, cấp độ, HP, MP, ATK, DEF.
- Attributes: STR, AGI, INT, VIT, DEX, WIS.
- Combat: CRIT, PEN, EVA, CDR, Break và các chỉ số chiến đấu.
- Elemental: Sát thương và kháng của 9 nguyên tố.

Giao diện vũ khí nên hiển thị:

- Hình ảnh và tên vũ khí.
- Độ hiếm.
- Cấp nâng cấp.
- Weapon ATK / MATK.
- Tốc độ đánh và tầm đánh.
- Thuộc tính phụ.
- Nguyên tố.
- Nội tại đặc biệt.
- Các lựa chọn nâng cấp.

## 3.10. DESIGN PRINCIPLES – NGUYÊN TẮC THIẾT KẾ

1. Mỗi chỉ số phải có tác dụng rõ ràng trong gameplay.
2. Không tạo quá nhiều chỉ số có tác dụng gần giống nhau.
3. Mỗi class cần có nhóm chỉ số ưu tiên khác nhau.
4. Vũ khí phải tạo ra sự khác biệt về phong cách chiến đấu.
5. Trang bị không nên chỉ tăng ATK và DEF.
6. Nguyên tố phải có vai trò trong chiến đấu và tương tác hệ thống.
7. Các chỉ số phần trăm cần có giới hạn hợp lý để tránh mất cân bằng.
8. Người chơi cần xem được nguồn hình thành tổng chỉ số nhân vật.

---

# 4. HỆ THỐNG NGUYÊN TỐ MA PHÁP

Thiết kế 9 nguyên tố:

FIRE – Hỏa
ICE – Băng

WOODEN - Mộc

WATER - Thủy
LIGHTNING – Lôi
WIND – Phong
EARTH – Thổ
LIGHT – Quang
DARKNESS – Hắc ám

Mỗi nguyên tố cần có:

- Màu sắc nhận diện riêng.
- Shader riêng.
- Particle system riêng.
- Hit effect.
- Projectile effect.
- Explosion effect.
- Casting animation.
- Ultimate animation.
- Âm thanh tương ứng.

Các nguyên tố phải có hệ thống tương tác và phản ứng với nhau.

### 4.1. Phản ứng 2 nguyên tố

#### FIRE – Hỏa

| **STT** | **Kết hợp**      | **Tên phản ứng**                |
| ------- | ---------------- | ------------------------------- |
| 1       | FIRE + ICE       | Thermal Shock – Sốc Nhiệt       |
| 2       | FIRE + WOODEN    | Wildfire – Hỏa Lâm              |
| 3       | FIRE + WATER     | Steam Eruption – Bạo Hơi        |
| 4       | FIRE + LIGHTNING | Plasma – Plasma                 |
| 5       | FIRE + WIND      | Inferno Cyclone – Hỏa Phong Bạo |
| 6       | FIRE + EARTH     | Magma – Dung Nham               |
| 7       | FIRE + LIGHT     | Solar Flare – Nhật Diệm         |
| 8       | FIRE + DARKNESS  | Hellfire – Hắc Viêm             |

#### ICE – Băng

| **STT** | **Kết hợp**     | **Tên phản ứng**               |
| ------- | --------------- | ------------------------------ |
| 9       | ICE + WOODEN    | Frozen Grove – Băng Lâm        |
| 10      | ICE + WATER     | Glacial Prison – Băng Ngục     |
| 11      | ICE + LIGHTNING | Cryo Storm – Lôi Băng          |
| 12      | ICE + WIND      | Blizzard – Bão Tuyết           |
| 13      | ICE + EARTH     | Crystal Formation – Tinh Thạch |
| 14      | ICE + LIGHT     | Sacred Frost – Thánh Băng      |
| 15      | ICE + DARKNESS  | Void Frost – Hư Băng           |

#### WOODEN – Mộc

| **STT** | **Kết hợp**        | **Tên phản ứng**            |
| ------- | ------------------ | --------------------------- |
| 16      | WOODEN + WATER     | Verdant Bloom – Sinh Trưởng |
| 17      | WOODEN + LIGHTNING | Thunderwood – Lôi Mộc       |
| 18      | WOODEN + WIND      | Pollen Storm – Phấn Hoa Bạo |
| 19      | WOODEN + EARTH     | Nature's Wrath – Địa Mộc    |
| 20      | WOODEN + LIGHT     | Sacred Garden – Thánh Lâm   |
| 21      | WOODEN + DARKNESS  | Blighted Forest – Hủ Mộc    |

#### WATER – Thủy

| **STT** | **Kết hợp**       | **Tên phản ứng**                |
| ------- | ----------------- | ------------------------------- |
| 22      | WATER + LIGHTNING | Electroshock – Điện Thủy        |
| 23      | WATER + WIND      | Tidal Cyclone – Thủy Long Quyển |
| 24      | WATER + EARTH     | Mudslide – Bùn Lũ               |
| 25      | WATER + LIGHT     | Holy Spring – Thánh Tuyền       |
| 26      | WATER + DARKNESS  | Abyssal Plague – Hắc Thủy       |

#### LIGHTNING – Lôi

| **STT** | **Kết hợp**          | **Tên phản ứng**           |
| ------- | -------------------- | -------------------------- |
| 27      | LIGHTNING + WIND     | Tempest – Lôi Bão          |
| 28      | LIGHTNING + EARTH    | Magnetic Rupture – Từ Chấn |
| 29      | LIGHTNING + LIGHT    | Divine Thunder – Thần Lôi  |
| 30      | LIGHTNING + DARKNESS | Void Lightning – Hắc Lôi   |

#### WIND – Phong

| **STT** | **Kết hợp**     | **Tên phản ứng**             |
| ------- | --------------- | ---------------------------- |
| 31      | WIND + EARTH    | Sandstorm – Sa Bão           |
| 32      | WIND + LIGHT    | Celestial Wind – Thiên Phong |
| 33      | WIND + DARKNESS | Shadow Gale – Ảnh Phong      |

#### EARTH – Thổ

| **STT** | **Kết hợp**      | **Tên phản ứng**             |
| ------- | ---------------- | ---------------------------- |
| 34      | EARTH + LIGHT    | Sacred Bastion – Thánh Thành |
| 35      | EARTH + DARKNESS | Abyssal Rift – Hắc Địa       |

#### LIGHT – Quang

| **STT** | **Kết hợp**      | **Tên phản ứng**    |
| ------- | ---------------- | ------------------- |
| 36      | LIGHT + DARKNESS | Eclipse – Nhật Thực |

## 4.2. Phản ứng 3 nguyên tố (84 phản ứng)

Danh sách được chia theo nguyên tố đầu tiên để dễ quản lý trong Unity.

## FIRE – Hỏa

| **STT** | **Kết hợp**                 | **Tên phản ứng**                            |
| ------- | --------------------------- | ------------------------------------------- |
| 37      | FIRE + ICE + WOODEN         | Frozen Inferno – Băng Hỏa Lâm               |
| 38      | FIRE + ICE + WATER          | Thermal Cataclysm – Đại Hủy Diệt Nhiệt      |
| 39      | FIRE + ICE + LIGHTNING      | Elemental Cataclysm – Hủy Diệt Nguyên Tố    |
| 40      | FIRE + ICE + WIND           | Frozen Inferno Cyclone – Băng Hỏa Phong Bạo |
| 41      | FIRE + ICE + EARTH          | Volcanic Glacier – Hỏa Sơn Băng             |
| 42      | FIRE + ICE + LIGHT          | Solar Frost – Nhật Quang Băng               |
| 43      | FIRE + ICE + DARKNESS       | Abyssal Frostfire – Hắc Băng Viêm           |
| 44      | FIRE + WOODEN + WATER       | Primordial Bloom – Nguyên Sinh Chi Hoa      |
| 45      | FIRE + WOODEN + LIGHTNING   | Thunderflame Forest – Lôi Hỏa Lâm           |
| 46      | FIRE + WOODEN + WIND        | Wildfire Tempest – Bão Lửa Rừng             |
| 47      | FIRE + WOODEN + EARTH       | Magma Roots – Dung Nham Cổ Mộc              |
| 48      | FIRE + WOODEN + LIGHT       | Sacred Sunwood – Thánh Nhật Mộc             |
| 49      | FIRE + WOODEN + DARKNESS    | Blighted Inferno – Hắc Hỏa Hủ Lâm           |
| 50      | FIRE + WATER + LIGHTNING    | Superheated Surge – Siêu Nhiệt Điện         |
| 51      | FIRE + WATER + WIND         | Steam Typhoon – Bão Hơi Nước                |
| 52      | FIRE + WATER + EARTH        | Volcanic Eruption – Núi Lửa Phun Trào       |
| 53      | FIRE + WATER + LIGHT        | Sacred Steam – Thánh Hỏa Vụ                 |
| 54      | FIRE + WATER + DARKNESS     | Abyssal Boil – Hắc Thủy Sôi                 |
| 55      | FIRE + LIGHTNING + WIND     | Thunderfire Tempest – Lôi Hỏa Bão           |
| 56      | FIRE + LIGHTNING + EARTH    | Magma Thunderquake – Lôi Địa Hỏa Chấn       |
| 57      | FIRE + LIGHTNING + LIGHT    | Divine Plasma – Thần Quang Plasma           |
| 58      | FIRE + LIGHTNING + DARKNESS | Chaos Inferno – Hỗn Mang Hắc Viêm           |
| 59      | FIRE + WIND + EARTH         | Volcanic Sandstorm – Hỏa Sa Bão             |
| 60      | FIRE + WIND + LIGHT         | Solar Tempest – Nhật Quang Bão              |
| 61      | FIRE + WIND + DARKNESS      | Hellstorm – Địa Ngục Phong Bạo              |
| 62      | FIRE + EARTH + LIGHT        | Sacred Magma – Thánh Dung Nham              |
| 63      | FIRE + EARTH + DARKNESS     | Abyssal Volcano – Hỏa Ngục Hắc Uyên         |
| 64      | FIRE + LIGHT + DARKNESS     | Eclipse Flame – Nhật Thực Viêm              |

## ICE – Băng

| **STT** | **Kết hợp**                | **Tên phản ứng**                           |
| ------- | -------------------------- | ------------------------------------------ |
| 65      | ICE + WOODEN + WATER       | Frozen Lifebloom – Băng Sinh Hoa           |
| 66      | ICE + WOODEN + LIGHTNING   | Frostwood Thunder – Băng Lâm Lôi           |
| 67      | ICE + WOODEN + WIND        | Frozen Pollen Storm – Băng Phấn Bạo        |
| 68      | ICE + WOODEN + EARTH       | Crystal Forest – Tinh Thạch Lâm            |
| 69      | ICE + WOODEN + LIGHT       | Sacred Frozen Garden – Thánh Băng Lâm      |
| 70      | ICE + WOODEN + DARKNESS    | Abyssal Frozen Grove – Hắc Băng Lâm        |
| 71      | ICE + WATER + LIGHTNING    | Frozen Thunderstorm – Băng Lôi Bạo         |
| 72      | ICE + WATER + WIND         | Eternal Blizzard – Băng Giá Vĩnh Hằng      |
| 73      | ICE + WATER + EARTH        | Glacial Quake – Băng Địa Chấn              |
| 74      | ICE + WATER + LIGHT        | Divine Glacier – Thánh Băng Hà             |
| 75      | ICE + WATER + DARKNESS     | Black Ice Abyss – Hắc Băng Uyên            |
| 76      | ICE + LIGHTNING + WIND     | Arctic Thunder Tempest – Cực Địa Lôi Bão   |
| 77      | ICE + LIGHTNING + EARTH    | Frozen Magnetic Rupture – Băng Từ Chấn     |
| 78      | ICE + LIGHTNING + LIGHT    | Celestial Frostbolt – Thiên Băng Lôi       |
| 79      | ICE + LIGHTNING + DARKNESS | Void Thunderfrost – Hư Không Lôi Băng      |
| 80      | ICE + WIND + EARTH         | Frozen Sandstorm – Băng Sa Bão             |
| 81      | ICE + WIND + LIGHT         | Celestial Blizzard – Thiên Thánh Băng Bão  |
| 82      | ICE + WIND + DARKNESS      | Void Tempest – Hư Không Băng Bạo           |
| 83      | ICE + EARTH + LIGHT        | Sacred Crystal Fortress – Thánh Tinh Thành |
| 84      | ICE + EARTH + DARKNESS     | Abyssal Crystal Prison – Hắc Tinh Ngục     |
| 85      | ICE + LIGHT + DARKNESS     | Eternal Eclipse Frost – Nhật Thực Băng     |

## WOODEN – Mộc

| **STT** | **Kết hợp**                   | **Tên phản ứng**                         |
| ------- | ----------------------------- | ---------------------------------------- |
| 86      | WOODEN + WATER + LIGHTNING    | Verdant Thunder – Lôi Sinh Mộc           |
| 87      | WOODEN + WATER + WIND         | Nature's Tempest – Thiên Nhiên Bão       |
| 88      | WOODEN + WATER + EARTH        | Worldroot – Thế Giới Cổ Mộc              |
| 89      | WOODEN + WATER + LIGHT        | World Tree – Thế Giới Thụ                |
| 90      | WOODEN + WATER + DARKNESS     | Corrupted Worldroot – Hủ Thực Cổ Mộc     |
| 91      | WOODEN + LIGHTNING + WIND     | Thunderbloom Storm – Lôi Hoa Bạo         |
| 92      | WOODEN + LIGHTNING + EARTH    | Ancient Thunderroot – Cổ Lôi Thụ         |
| 93      | WOODEN + LIGHTNING + LIGHT    | Divine Verdant Thunder – Thánh Lôi Mộc   |
| 94      | WOODEN + LIGHTNING + DARKNESS | Abyssal Thunderwood – Hắc Lôi Mộc        |
| 95      | WOODEN + WIND + EARTH         | Primordial Forest – Nguyên Thủy Sâm Lâm  |
| 96      | WOODEN + WIND + LIGHT         | Celestial Bloom – Thiên Quang Hoa        |
| 97      | WOODEN + WIND + DARKNESS      | Shadowthorn Tempest – Hắc Đằng Phong Bạo |
| 98      | WOODEN + EARTH + LIGHT        | Sacred Worldroot – Thánh Cổ Mộc          |
| 99      | WOODEN + EARTH + DARKNESS     | Abyssal Root Plague – Hắc Địa Căn        |
| 100     | WOODEN + LIGHT + DARKNESS     | Twilight Grove – Hoàng Hôn Thánh Lâm     |

## WATER – Thủy

| **STT** | **Kết hợp**                  | **Tên phản ứng**                      |
| ------- | ---------------------------- | ------------------------------------- |
| 101     | WATER + LIGHTNING + WIND     | Storm Surge – Hải Lôi Bão             |
| 102     | WATER + LIGHTNING + EARTH    | Stormquake – Lôi Địa Chấn             |
| 103     | WATER + LIGHTNING + LIGHT    | Divine Storm – Thần Thánh Lôi Vũ      |
| 104     | WATER + LIGHTNING + DARKNESS | Abyssal Thunderstorm – Hắc Lôi Hải    |
| 105     | WATER + WIND + EARTH         | Tidal Landslide – Thủy Thổ Đại Hồng   |
| 106     | WATER + WIND + LIGHT         | Celestial Tide – Thiên Thủy Triều     |
| 107     | WATER + WIND + DARKNESS      | Abyssal Maelstrom – Hắc Hải Tuyền Qua |
| 108     | WATER + EARTH + LIGHT        | Sacred Springfall – Thánh Tuyền Lưu   |
| 109     | WATER + EARTH + DARKNESS     | Black Mud Abyss – Hắc Nê Uyên         |
| 110     | WATER + LIGHT + DARKNESS     | Twilight Tide – Nhật Thực Thủy Triều  |

## LIGHTNING – Lôi

| **STT** | **Kết hợp**                  | **Tên phản ứng**                         |
| ------- | ---------------------------- | ---------------------------------------- |
| 111     | LIGHTNING + WIND + EARTH     | Thunder Sandstorm – Lôi Sa Bạo           |
| 112     | LIGHTNING + WIND + LIGHT     | Celestial Thunderstorm – Thiên Lôi Bạo   |
| 113     | LIGHTNING + WIND + DARKNESS  | Void Tempest – Hắc Lôi Phong Bạo         |
| 114     | LIGHTNING + EARTH + LIGHT    | Celestial Judgment – Thiên Phạt          |
| 115     | LIGHTNING + EARTH + DARKNESS | Abyssal Magnetic Rift – Hắc Từ Liệt      |
| 116     | LIGHTNING + LIGHT + DARKNESS | Divine Annihilation – Thần Phạt Hư Không |

## WIND – Phong

| **STT** | **Kết hợp**             | **Tên phản ứng**                      |
| ------- | ----------------------- | ------------------------------------- |
| 117     | WIND + EARTH + LIGHT    | Sacred Sandstorm – Thánh Sa Bão       |
| 118     | WIND + EARTH + DARKNESS | Abyssal Dust Vortex – Hắc Địa Phong   |
| 119     | WIND + LIGHT + DARKNESS | Eclipse Tempest – Nhật Thực Phong Bạo |

## EARTH – Thổ

| **STT** | **Kết hợp**              | **Tên phản ứng**                       |
| ------- | ------------------------ | -------------------------------------- |
| 120     | EARTH + LIGHT + DARKNESS | Duality Rupture – Song Nguyên Địa Chấn |

Phản ứng nguyên tố phải tác động trực tiếp đến gameplay, damage, trạng thái kẻ địch và môi trường.

---

# 5. HỆ THỐNG COMBAT

Xây dựng combat 3D có nhịp độ nhanh, linh hoạt và có chiều sâu.

Thiết kế theo hướng Third-Person Action Combat.

Nhân vật có:

- Basic Attack.
- Charged Attack.
- Combo Attack.
- Dodge.
- Dash.
- Jump.
- Air Attack.
- Lock-on Target.
- Elemental Skill.
- Elemental Burst.
- Ultimate.
- Block.
- Parry nếu phù hợp với class.
- Weapon Switching.

Yêu cầu combat:

- Có hitbox và hurtbox chính xác.
- Có animation blending.
- Có combo animation.
- Có hit reaction.
- Có stagger.
- Có knockback.
- Có invincibility frame cho một số kỹ năng né tránh.
- Có damage calculation.
- Có critical hit.
- Có elemental damage.
- Có resistance.
- Có cooldown.
- Có stamina và mana nếu phù hợp với hệ thống chiến đấu.


## 5.1. CLASS COMBAT SYSTEM – HỆ THỐNG CHIẾN ĐẤU CÁC CLASS

Mỗi class phải sở hữu phong cách chiến đấu, bộ combo, kỹ năng, tài nguyên class, cơ chế đặc trưng, cách sử dụng vũ khí và hệ thống animation riêng biệt.

Không sử dụng chung toàn bộ animation, combo hoặc nhịp độ chiến đấu giữa các class. Các class có thể chia sẻ những chuyển động cơ bản như chạy, nhảy và né tránh, nhưng animation tấn công, kỹ năng và chuỗi combo phải thể hiện rõ bản sắc của từng class.

Hệ thống combat phải hỗ trợ:
- Đánh thường (Basic Attack).
- Đánh cường hóa (Charged Attack).
- Combo liên hoàn (Combo Attack).
- Tấn công khi di chuyển (Movement Attack).
- Phản công sau khi né (Dodge Counter).
- Tấn công trên không (Aerial Attack).
- Kỹ năng chủ động (Active Skills).
- Kỹ năng tối thượng (Ultimate Skill).
- Phòng thủ, đỡ đòn và phản đòn (Block, Parry, Counter).
- Tương tác nguyên tố và phản ứng nguyên tố.
- Tài nguyên chiến đấu riêng cho từng class.

---

### 5.1.1. FIGHTER – ĐẤU SĨ

**Vai trò:** Cận chiến, chống chịu, gây sát thương ổn định và kiểm soát đối thủ.

**Phong cách chiến đấu:**
- Sử dụng sức mạnh thể chất để áp đảo kẻ địch.
- Kết hợp những đòn đánh mạnh và chuỗi combo liên tục.
- Có khả năng phòng thủ và chống chịu tốt.
- Sử dụng khiên để Block nếu trang bị vũ khí phù hợp.
- Có khả năng phản công sau khi né tránh hoặc phòng thủ thành công.

#### 5.1.1.1. Vũ khí

Vũ khí chính:
- Sword – Kiếm.
- Greatsword – Đại kiếm.
- Axe – Rìu.
- Hammer – Búa.
- Shield – Khiên.

Mỗi loại vũ khí có tốc độ đánh, sát thương, tầm đánh, trọng lượng và bộ animation riêng.

**Sword – Kiếm:**
- Tốc độ đánh cân bằng.
- Combo linh hoạt.
- Có thể kết hợp tấn công và phòng thủ.

**Greatsword – Đại kiếm:**
- Tốc độ đánh chậm.
- Sát thương mỗi đòn cao.
- Có khả năng phá thế phòng thủ tốt.

**Axe – Rìu:**
- Sát thương mạnh.
- Có khả năng gây mất thăng bằng.
- Phù hợp với các đòn đánh nặng.

**Hammer – Búa:**
- Sát thương và khả năng phá giáp cao.
- Có thể tạo hiệu ứng choáng hoặc đẩy lùi.
- Tốc độ đánh chậm và yêu cầu thời điểm tấn công hợp lý.

**Shield – Khiên:**
- Hỗ trợ Block và phòng thủ.
- Giảm sát thương nhận vào khi đỡ đòn.
- Có thể mở khóa Shield Counter hoặc Shield Bash.

#### 5.1.1.2. Tài nguyên class – Chiến Ý

Tên tiếng Anh: `Battle Spirit`

Chiến Ý là nguồn năng lượng chiến đấu đặc trưng của Đấu Sĩ, thể hiện tinh thần chiến đấu và khả năng duy trì áp lực trong giao tranh.

- Chiến Ý tối đa mặc định: 100.
- Tăng khi gây sát thương lên kẻ địch.
- Tăng thêm khi chống chịu sát thương.
- Có thể nhận thêm Chiến Ý khi Block hoặc Parry thành công.
- Khi thanh Chiến Ý đạt 100, người chơi có thể kích hoạt trạng thái cường hóa.
- Khi trạng thái cường hóa kết thúc, thanh Chiến Ý trở về giá trị ban đầu theo thiết kế kỹ năng.

#### 5.1.1.3. Hệ thống combo cơ bản

**Basic Combo:**
- Đòn 1 – Quick Strike: Đòn đánh mở đầu nhanh.
- Đòn 2 – Heavy Slash: Chém mạnh theo hướng ngang.
- Đòn 3 – Rising Strike: Đánh từ dưới lên.
- Đòn 4 – Crushing Blow: Đòn đánh mạnh gây mất thăng bằng.
- Đòn 5 – Final Smash: Đòn kết thúc combo có sát thương cao.

Combo có thể thay đổi theo loại vũ khí đang trang bị.

**Charged Attack:**
- Giữ nút đánh để tích lực.
- Thực hiện đòn đánh cường hóa khi hoàn tất tích lực.
- Tăng sát thương và khả năng phá thế.
- Có thể tạo hiệu ứng đẩy lùi tùy loại vũ khí.

**Movement Attack:**
- Nhấn nút đánh khi đang chạy hoặc di chuyển.
- Thực hiện đòn đánh áp sát mục tiêu.
- Giúp Đấu Sĩ rút ngắn khoảng cách với kẻ địch.

**Dodge Counter:**
- Nhấn nút đánh sau khi né tránh.
- Thực hiện đòn phản công nhanh.
- Có thể nối tiếp thành combo cơ bản.

**Aerial Combo:**
- Đòn 1: Đánh trên không.
- Đòn 2: Chém liên tiếp khi đang ở trên không.
- Đòn 3: Đòn đánh kết thúc đưa mục tiêu xuống mặt đất.

#### 5.1.1.4. Hệ thống phòng thủ

**Block:**
- Sử dụng chuột phải khi nhân vật đang trang bị khiên.
- Giảm sát thương nhận vào theo chỉ số phòng thủ và góc đỡ.
- Tiêu hao Stamina khi duy trì Block.
- Không thể Block mọi loại đòn đánh của Boss.

**Shield Bash:**
- Sử dụng khiên để tấn công trực tiếp.
- Gây sát thương và làm gián đoạn một số hành động của kẻ địch.

**Parry:**
- Đỡ đòn đúng thời điểm.
- Giảm hoặc vô hiệu hóa sát thương của đòn đánh có thể Parry.
- Tạo cơ hội phản công.

#### 5.1.1.5. Bộ kỹ năng

**Q – Shield Bash:**
- Lao tới và dùng khiên đánh mạnh vào mục tiêu.
- Gây sát thương và có khả năng làm gián đoạn đối thủ.
- Yêu cầu trang bị khiên.

**E – Ground Slam:**
- Đập vũ khí xuống mặt đất.
- Tạo sóng xung kích gây sát thương diện rộng.
- Có khả năng làm mất thăng bằng kẻ địch gần đó.

**R – Berserker Charge:**
- Lao nhanh về phía trước.
- Gây sát thương lên những mục tiêu trên đường di chuyển.
- Có thể kết hợp với combo cận chiến.

**F – Battle Frenzy:**
- Giải phóng toàn bộ Chiến Ý.
- Kích hoạt trạng thái cường hóa trong thời gian giới hạn.
- Tăng các chỉ số chiến đấu theo thiết kế cân bằng.
- Mức tăng 10% là giá trị đề xuất ban đầu.
- Có hiệu ứng hình ảnh, âm thanh và animation riêng.

#### 5.1.1.6. Cơ chế đặc trưng – Battle Spirit

Khi Chiến Ý đạt mức tối đa, Đấu Sĩ có thể kích hoạt Battle Frenzy.

Hiệu ứng đề xuất:
- ATK: +10%.
- DEF: +10%.
- Stagger Resistance: +10%.
- Hiệu ứng đòn đánh được cường hóa.
- Một số kỹ năng có thể thay đổi animation hoặc hiệu ứng.

Các giá trị trên là thông số khởi tạo và cần được kiểm thử để tránh Đấu Sĩ vừa gây sát thương quá cao vừa có khả năng chống chịu vượt trội.

#### 5.1.1.7. Animation và nhịp độ chiến đấu

- Đánh thường: 0.45–0.8 giây mỗi đòn, tùy vũ khí.
- Đánh nặng: 0.9–1.5 giây.
- Kỹ năng đặc biệt: 0.8–1.8 giây.
- Animation tập trung vào sức nặng vũ khí, chuyển trọng tâm và lực va chạm.
- Có animation riêng cho Block, Parry, Shield Bash, Dodge Counter và Finisher.
- Greatsword, Axe và Hammer phải có chuyển động khác biệt với Sword.
- Animation khi mang khiên phải được xử lý riêng với trạng thái không trang bị khiên.

---

### 5.1.2. ASSASSIN – SÁT THỦ

**Vai trò:** Sát thương đơn mục tiêu, cơ động cao, tấn công nhanh và khai thác sơ hở của đối thủ.

**Phong cách chiến đấu:**
- Ưu tiên tốc độ, khả năng áp sát và né tránh.
- Sử dụng combo liên hoàn để duy trì áp lực.
- Có khả năng tiếp cận và rút lui nhanh.
- Tập trung vào sát thương chí mạng.
- Khai thác vị trí và thời điểm tấn công để gây sát thương hiệu quả.
- Có khả năng đánh dấu mục tiêu và kích hoạt kỹ năng kết liễu.

#### 5.1.2.1. Vũ khí

Vũ khí chính:
- Dagger – Dao găm.
- Dual Daggers – Song đoản đao.
- Dual Shadow Blades – Song đao bóng tối.

Mỗi loại vũ khí có tốc độ đánh, tầm đánh và animation riêng.

**Dagger – Dao găm:**
- Tốc độ đánh nhanh.
- Tập trung vào những đòn tấn công chính xác.
- Phù hợp với combo ngắn và phản công.

**Dual Daggers – Song đoản đao:**
- Sử dụng hai vũ khí để tấn công liên tục.
- Có chuỗi combo nhiều đòn.
- Tốc độ đánh cao.
- Phù hợp với lối chơi áp sát và né tránh.

**Dual Shadow Blades – Song đao bóng tối:**
- Vũ khí đặc biệt mang năng lượng Hắc Ám.
- Có hiệu ứng bóng tối trong các đòn đánh.
- Có thể cường hóa kỹ năng bằng Shadow Energy.

#### 5.1.2.2. Tài nguyên class – Ảnh Năng

Tên tiếng Anh: `Shadow Energy`

Ảnh Năng là nguồn năng lượng đặc trưng của Sát Thủ, được sử dụng để cường hóa đòn đánh và kích hoạt kỹ năng bóng tối.

- Ảnh Năng tối đa mặc định: 100.
- Tăng khi đánh trúng kẻ địch.
- Tăng thêm khi thực hiện Perfect Dodge.
- Tăng khi thực hiện combo liên tục.
- Có thể nhận thêm Ảnh Năng khi tấn công mục tiêu được đánh dấu.
- Tiêu hao khi sử dụng kỹ năng bóng tối và kỹ năng cường hóa.
- Một số kỹ năng có thể tiêu hao toàn bộ Ảnh Năng để gây sát thương lớn.

#### 5.1.2.3. Hệ thống combo cơ bản

**Dual Daggers Combo:**
- Đòn 1 – Quick Slash: Chém nhanh bằng dao găm bên phải.
- Đòn 2 – Reverse Slash: Đổi tay và chém ngược.
- Đòn 3 – Cross Cut: Chém chéo bằng cả hai dao.
- Đòn 4 – Shadow Flurry: Tấn công liên tiếp với tốc độ cao.
- Đòn 5 – Fatal Strike: Đòn kết thúc combo gây sát thương lớn.

**Charged Attack:**
- Giữ nút đánh để tích tụ Ảnh Năng.
- Thực hiện một đòn đánh cường hóa.
- Có thể tạo hiệu ứng bóng tối và tăng khả năng phá thế.
- Một số loại vũ khí có thể tạo nhiều nhát chém liên tiếp.

**Movement Attack:**
- Tấn công khi đang chạy hoặc Dash.
- Sát Thủ lao tới mục tiêu và thực hiện một đòn chém nhanh.
- Có thể nối tiếp combo nếu đánh trúng.

**Dodge Counter:**
- Nhấn nút đánh ngay sau khi né.
- Thực hiện đòn phản công nhanh.
- Có thể tạo thêm Ảnh Năng.
- Perfect Dodge có thể mở khóa một biến thể phản công mạnh hơn.

**Aerial Combo:**
- Tấn công liên tiếp khi đang ở trên không.
- Có thể kết hợp đòn chém và Dash trên không.
- Đòn kết thúc có thể đưa nhân vật lao xuống mặt đất và gây sát thương.

#### 5.1.2.4. Bộ kỹ năng

**Q – Shadow Step:**
- Di chuyển nhanh về phía mục tiêu hoặc hướng chỉ định.
- Có thể vượt qua một khoảng cách ngắn.
- Tạo cơ hội tiếp cận hoặc thoát khỏi giao tranh.
- Có thể mở rộng thành kỹ năng Dash trên không.

**E – Phantom Slash:**
- Thực hiện chuỗi chém tốc độ cao.
- Gây nhiều lần sát thương lên mục tiêu.
- Có thể thay đổi số nhát chém theo lượng Ảnh Năng tiêu hao.

**R – Shadow Clone:**
- Tạo phân thân bóng tối hỗ trợ tấn công.
- Phân thân thực hiện một chuỗi đòn đánh mô phỏng.
- Gây sát thương theo chỉ số và hệ số riêng.
- Có thời gian tồn tại giới hạn.

**F – Nightfall Execution:**
- Tiêu hao lượng lớn Ảnh Năng.
- Thực hiện chuỗi tấn công bóng tối đặc biệt lên mục tiêu.
- Gây sát thương lớn.
- Có hiệu ứng và animation riêng.
- Hiệu quả được tăng cường khi mục tiêu đang chịu Shadow Mark.

#### 5.1.2.5. Cơ chế đặc trưng – Shadow Mark (Ảnh Ấn)

Sát Thủ có khả năng đánh dấu mục tiêu bằng Ảnh Ấn.

- Một số kỹ năng có thể áp dụng Ảnh Ấn lên kẻ địch.
- Mục tiêu được đánh dấu hiển thị hiệu ứng riêng.
- Tấn công mục tiêu được đánh dấu có thể tích lũy điểm Ảnh Ấn.
- Khi đạt đủ điều kiện, người chơi có thể kích hoạt kỹ năng cường hóa.
- Một số kỹ năng có thể tiêu hao Ảnh Ấn để gây sát thương bổ sung.
- Ảnh Ấn có thời gian duy trì và giới hạn số lượng mục tiêu.

Ảnh Ấn không mặc định khiến mọi đòn đánh trở thành chí mạng. CRIT Rate và CRIT DMG vẫn được tính theo hệ thống chỉ số chung.

#### 5.1.2.6. Cơ chế đặc trưng – Shadow Execution

Shadow Execution là cơ chế cường hóa đòn kết thúc của Sát Thủ.

Điều kiện kích hoạt:
- Mục tiêu đã chịu đủ số tầng Ảnh Ấn.
- Sát Thủ có đủ Ảnh Năng.
- Kỹ năng kết liễu không trong thời gian hồi chiêu.

Hiệu ứng:
- Thực hiện một chuỗi tấn công đặc biệt.
- Tiêu hao Ảnh Năng hoặc Ảnh Ấn theo thiết kế kỹ năng.
- Gây sát thương dựa trên ATK và hệ số kỹ năng.
- Có thể nhận thêm sát thương nếu mục tiêu đang chịu hiệu ứng nguyên tố phù hợp.

Đối với Boss, Shadow Execution phải sử dụng phiên bản sát thương và animation phù hợp, không tự động tiêu diệt Boss hoặc bỏ qua cơ chế chiến đấu của Boss.

#### 5.1.2.7. Animation và nhịp độ chiến đấu

- Đánh thường: 0.25–0.5 giây mỗi đòn.
- Đánh nặng: 0.6–1 giây.
- Kỹ năng đặc biệt: 0.4–1.2 giây.
- Animation tập trung vào tốc độ, chuyển động linh hoạt và thay đổi hướng tấn công.
- Có animation riêng cho Dual Daggers, Shadow Step, Phantom Slash và Shadow Execution.
- Combo phải có khả năng nối đòn nhanh.
- Có animation riêng cho Dodge Counter và Aerial Combo.
- Không sử dụng chung toàn bộ animation của Fighter cho Assassin.

---

### 5.1.3. MAGE – PHÁP SƯ

**Vai trò:** Sát thương phép thuật tầm xa, sát thương diện rộng, khống chế và khai thác phản ứng nguyên tố.

**Phong cách chiến đấu:**
- Duy trì khoảng cách với kẻ địch.
- Sử dụng phép thuật liên tục để gây sát thương.
- Tích tụ ma lực để cường hóa phép thuật.
- Kết hợp nhiều nguyên tố để tạo phản ứng nguyên tố.
- Sử dụng kỹ năng diện rộng để kiểm soát chiến trường.

#### 5.1.3.1. Vũ khí

Vũ khí chính:
- Staff – Trượng phép.
- Wand – Đũa phép.

**Staff – Trượng phép:**
- Tầm thi triển rộng.
- Tốc độ thi triển chậm hơn.
- Có khả năng cường hóa kỹ năng diện rộng.
- Phù hợp với phép thuật có sức công phá lớn.

**Wand – Đũa phép:**
- Tốc độ thi triển nhanh.
- Combo phép thuật liên tục.
- Thời gian niệm phép ngắn.
- Phù hợp với lối chơi linh hoạt.

#### 5.1.3.2. Tài nguyên class – Ma Lực

Tên tiếng Anh: `Arcane Power`

- Ma Lực tối đa mặc định: 100.
- Tích lũy khi phép thuật đánh trúng kẻ địch.
- Nhận thêm Ma Lực khi tạo phản ứng nguyên tố.
- Một số kỹ năng có thể hồi Ma Lực.
- Kỹ năng nâng cao và Ultimate tiêu hao Ma Lực.
- Không được tích lũy vượt quá giới hạn tối đa.

#### 5.1.3.3. Hệ thống combo cơ bản

**Staff Combo:**
- Đòn 1 – Arcane Bolt: Phóng một luồng ma lực.
- Đòn 2 – Arcane Burst: Phóng liên tiếp các viên đạn ma thuật.
- Đòn 3 – Elemental Strike: Tạo một đòn đánh nguyên tố mạnh.
- Đòn 4 – Arcane Detonation: Kích nổ ma lực tại vị trí mục tiêu.

**Wand Combo:**
- Đòn 1 – Quick Spell: Thi triển phép thuật nhanh.
- Đòn 2 – Double Cast: Phóng hai phép thuật liên tiếp.
- Đòn 3 – Elemental Chain: Tạo chuỗi tấn công nguyên tố.
- Đòn 4 – Arcane Explosion: Giải phóng vụ nổ ma thuật.

**Charged Attack:**
- Giữ nút đánh nặng để tích tụ ma lực.
- Khi hoàn tất, phép thuật được cường hóa.
- Tăng sát thương, phạm vi hoặc số lượng đạn phép.
- Có thể thay đổi hiệu ứng nguyên tố.

#### 5.1.3.4. Bộ kỹ năng

**Q – Elemental Orb:**
- Tạo quả cầu nguyên tố và phóng về phía mục tiêu.
- Gây sát thương khi va chạm.
- Có thể kích hoạt phản ứng nguyên tố.

**E – Arcane Wave:**
- Phóng sóng ma lực theo hướng chỉ định.
- Gây sát thương trên đường di chuyển.
- Có thể đẩy lùi hoặc làm gián đoạn kẻ địch.

**R – Elemental Domain:**
- Tạo vùng năng lượng nguyên tố.
- Gây sát thương liên tục.
- Áp dụng hiệu ứng nguyên tố tương ứng.
- Có thể kết hợp với nguyên tố khác để tạo phản ứng.

**F – Arcane Burst:**
- Giải phóng lượng lớn Ma Lực.
- Gây sát thương diện rộng.
- Có hiệu ứng hình ảnh và animation riêng.

#### 5.1.3.5. Cơ chế đặc trưng – Elemental Charge

Pháp Sư có thể tích tụ năng lượng nguyên tố để cường hóa phép thuật.

- Cấp 1: Phép thuật thông thường.
- Cấp 2: Tăng sát thương, phạm vi hoặc số lượng đạn phép.
- Cấp 3: Thay đổi hình dạng phép thuật, tăng hiệu quả nguyên tố hoặc tạo hiệu ứng đặc biệt.

Không bắt buộc tất cả kỹ năng đều có ba cấp tích tụ.

#### 5.1.3.6. Animation và nhịp độ chiến đấu

- Đòn đánh thường: 0.5–0.8 giây mỗi đòn.
- Phép thuật nhanh: 0.3–0.8 giây.
- Niệm phép: 0.8–2 giây.
- Phép thuật mạnh: 1.5–3 giây.
- Animation riêng cho giơ trượng, vận phép, niệm chú, phóng phép và kết thúc thi triển.
- Có thể di chuyển chậm khi thi triển phép thông thường.
- Một số phép mạnh yêu cầu đứng yên.
- Cho phép hủy một số kỹ năng bằng Dodge nếu kỹ năng hỗ trợ Cancel.

---

### 5.1.4. SWORDSMAN – KIẾM SĨ

**Vai trò:** Sát thương cận chiến, tấn công liên tục, phản đòn và phá thế phòng thủ.

**Phong cách chiến đấu:**
- Áp sát mục tiêu và duy trì áp lực bằng combo.
- Kết hợp đòn đánh nhanh và đòn đánh nặng.
- Sử dụng Parry và Perfect Dodge để phản công.
- Chuyển đổi kiếm thế để thích nghi với tình huống chiến đấu.
- Có khả năng gây sát thương ổn định.

#### 5.1.4.1. Vũ khí

Vũ khí chính:
- Sword – Kiếm đơn.
- Katana – Đao Nhật.
- Rapier – Kiếm mảnh.

**Sword – Kiếm đơn:**
- Cân bằng giữa tốc độ và sát thương.
- Combo linh hoạt.
- Kết hợp tấn công và phòng thủ.

**Katana – Đao Nhật:**
- Tốc độ ra đòn nhanh.
- Tập trung vào các nhát chém liên tiếp.
- Có đòn kết liễu mạnh.

**Rapier – Kiếm mảnh:**
- Tập trung vào đâm xuyên.
- Tốc độ ra đòn cao.
- Có khả năng tấn công chính xác.

#### 5.1.4.2. Tài nguyên class – Kiếm Ý

Tên tiếng Anh: `Sword Intent`

- Kiếm Ý tối đa mặc định: 100.
- Tăng khi đánh trúng kẻ địch.
- Tăng thêm khi thực hiện Perfect Dodge.
- Tăng khi Parry thành công.
- Tiêu hao khi sử dụng kỹ năng kiếm thuật nâng cao.
- Một số kỹ năng được cường hóa khi Kiếm Ý đạt ngưỡng nhất định.

#### 5.1.4.3. Hệ thống combo cơ bản

**Sword Combo:**
- Đòn 1 – Quick Slash: Chém ngang nhanh.
- Đòn 2 – Rising Slash: Chém từ dưới lên.
- Đòn 3 – Cross Slash: Thực hiện hai nhát chém liên tiếp.
- Đòn 4 – Heavy Finisher: Chém mạnh để kết thúc combo.

**Katana Combo:**
- Đòn 1 – Swift Draw: Rút kiếm và chém nhanh.
- Đòn 2 – Flowing Cut: Chém liên tiếp.
- Đòn 3 – Crescent Slash: Chém vòng cung.
- Đòn 4 – Final Sever: Nhát chém kết thúc.

**Rapier Combo:**
- Đòn 1 – Quick Thrust: Đâm nhanh.
- Đòn 2 – Double Thrust: Đâm hai lần liên tiếp.
- Đòn 3 – Piercing Lunge: Lao tới và đâm xuyên.
- Đòn 4 – Fatal Point: Đòn đâm kết thúc combo.

**Charged Attack:**
- Giữ nút đánh nặng để tích lực.
- Thực hiện một nhát chém mạnh.
- Có khả năng phá thế phòng thủ cao.

**Dash Attack:**
- Tấn công trong khi lao tới mục tiêu.
- Giúp Kiếm Sĩ áp sát nhanh.
- Có thể nối tiếp thành combo.

**Aerial Combo:**
- Tấn công khi đang ở trên không.
- Có thể thực hiện nhiều nhát chém.
- Có đòn kết thúc đánh mục tiêu xuống mặt đất.

#### 5.1.4.4. Bộ kỹ năng

**Q – Blade Dance:**
- Thực hiện chuỗi kiếm thuật liên tiếp.
- Gây nhiều lần sát thương.
- Thay đổi chuỗi tấn công theo loại vũ khí.

**E – Piercing Edge:**
- Lao tới và đâm xuyên mục tiêu.
- Gây sát thương tập trung.
- Có khả năng phá thế phòng thủ.

**R – Wind Cutter:**
- Vung kiếm tạo luồng kiếm khí.
- Tấn công mục tiêu ở khoảng cách trung bình.
- Gây sát thương trên đường di chuyển.

**F – Sword Domain:**
- Tạo vùng kiếm vực xung quanh nhân vật.
- Cường hóa kiếm thuật trong thời gian hiệu lực.
- Tăng hiệu quả một số combo và kỹ năng.

#### 5.1.4.5. Cơ chế đặc trưng – Kiếm Thế

**Thủ Thế:**
- Kích hoạt khi phòng thủ hoặc Parry.
- Tập trung vào khả năng chống đỡ và phản công.
- Tạo cơ hội chuyển sang Riposte.

**Công Thế:**
- Tích lũy khi liên tục tấn công.
- Cường hóa một số đòn đánh trong combo.
- Tăng khả năng duy trì áp lực.

**Phá Thế:**
- Kích hoạt thông qua đòn đánh nặng hoặc kỹ năng phá thế.
- Tăng khả năng làm mất thăng bằng và phá phòng thủ đối thủ.

Các trạng thái phải có animation, hiệu ứng và tín hiệu UI riêng.

#### 5.1.4.6. Cơ chế Parry và Counter Attack

**Parry:**
- Thực hiện phòng thủ đúng thời điểm đối thủ tấn công.
- Nếu thành công, giảm hoặc vô hiệu hóa sát thương của đòn đánh có thể Parry.
- Tạo cơ hội phản công.

**Perfect Dodge:**
- Né tránh đúng thời điểm.
- Tăng Kiếm Ý.
- Có thể mở khóa Counter Attack.

**Riposte:**
- Kích hoạt sau Parry thành công.
- Thực hiện đòn phản công đặc biệt.
- Gây sát thương và tăng khả năng phá thế.

**Counter Slash:**
- Kích hoạt sau Perfect Dodge.
- Thực hiện đòn chém phản công nhanh.
- Có thể nối tiếp combo.

Không phải tất cả đòn đánh của Boss đều có thể Parry.

#### 5.1.4.7. Animation và nhịp độ chiến đấu

- Đòn đánh thường: 0.35–0.6 giây mỗi đòn.
- Đòn đánh nặng: 0.8–1.2 giây.
- Kỹ năng đặc biệt: 0.7–1.5 giây.
- Animation tập trung vào chuyển trọng tâm, bước chân, xoay hông và đường kiếm.
- Có animation riêng cho Parry, Riposte, Counter, Finisher và Aerial Combo.
- Không sử dụng chung animation đánh kiếm cho tất cả loại vũ khí.

---

### 5.1.5. ARCHER – CUNG THỦ

**Vai trò:** Sát thương tầm xa, tấn công chính xác, đánh dấu mục tiêu và kiểm soát khu vực.

**Phong cách chiến đấu:**
- Duy trì khoảng cách với kẻ địch.
- Kết hợp bắn nhanh và ngắm bắn chính xác.
- Tích tụ lực để tăng sức mạnh mũi tên.
- Khai thác điểm yếu của mục tiêu.
- Sử dụng kỹ năng diện rộng để kiểm soát chiến trường.

#### 5.1.5.1. Vũ khí

Vũ khí chính:
- Bow – Cung.
- Longbow – Cung dài.
- Shortbow – Cung ngắn.
- Recurve Bow – Cung phản khúc.

**Longbow – Cung dài:**
- Tầm bắn xa.
- Sát thương mỗi mũi tên cao.
- Thời gian kéo dây lâu.
- Phù hợp với ngắm bắn chính xác.

**Shortbow – Cung ngắn:**
- Tốc độ bắn nhanh.
- Dễ dàng kết hợp bắn và di chuyển.
- Phù hợp với lối chơi cơ động.

**Recurve Bow – Cung phản khúc:**
- Cân bằng giữa tốc độ và sức mạnh.
- Hỗ trợ nhiều phong cách chiến đấu.

#### 5.1.5.2. Tài nguyên class – Tập Trung

Tên tiếng Anh: `Focus`

- Tập Trung tối đa mặc định: 100.
- Tăng khi bắn trúng mục tiêu.
- Nhận thêm Tập Trung khi đánh trúng điểm yếu.
- Một số kỹ năng có thể hồi Tập Trung.
- Tiêu hao khi sử dụng kỹ năng đặc biệt.
- Một số đòn bắn cường hóa yêu cầu lượng Tập Trung nhất định.

#### 5.1.5.3. Hệ thống combo cơ bản

Archer có hai chế độ chiến đấu:

**Hip Fire – Bắn tự do:**
- Không yêu cầu chuyển sang chế độ ngắm.
- Tốc độ bắn nhanh.
- Độ chính xác thấp hơn.
- Phù hợp khi di chuyển hoặc đối đầu nhiều mục tiêu.

**Aim Mode – Ngắm bắn:**
- Giữ nút ngắm để chuyển sang chế độ ngắm cung.
- Có tâm ngắm và khả năng điều chỉnh hướng bắn.
- Tăng độ chính xác.
- Có thể nhắm vào điểm yếu.
- Giảm tốc độ di chuyển khi đang ngắm.

**Quick Shot Combo:**
- Đòn 1 – Quick Shot: Bắn nhanh một mũi tên.
- Đòn 2 – Double Shot: Bắn hai mũi tên liên tiếp.
- Đòn 3 – Triple Shot: Bắn ba mũi tên theo hình quạt.
- Đòn 4 – Piercing Shot: Bắn mũi tên có khả năng xuyên mục tiêu.

**Charged Attack:**
- Giữ nút bắn để kéo dây cung.
- Tích lực trong thời gian nhất định.
- Tăng sát thương và khả năng xuyên giáp theo cấp độ tích lực.
- Một số loại mũi tên có thể được cường hóa bằng nguyên tố.

**Moving Shot:**
- Bắn tên trong khi di chuyển.
- Có thể vừa lùi vừa bắn.
- Độ chính xác hoặc sát thương có thể giảm tùy trạng thái di chuyển.

**Aerial Shot:**
- Bắn tên khi đang ở trên không.
- Có animation kéo dây và thả tên riêng.
- Có thể kết hợp với kỹ năng di chuyển trên không.

#### 5.1.5.4. Bộ kỹ năng

**Q – Hunter's Mark:**
- Đánh dấu một mục tiêu.
- Hiển thị dấu ấn trên mục tiêu.
- Tăng hiệu quả tấn công lên mục tiêu được đánh dấu.
- Có thời gian duy trì và thời gian hồi chiêu riêng.

**E – Rain of Arrows:**
- Bắn một loạt mũi tên lên không trung.
- Tên rơi xuống khu vực được chỉ định.
- Gây sát thương diện rộng.
- Có thể áp dụng nguyên tố của vũ khí.

**R – Piercing Arrow:**
- Tích lực và bắn một mũi tên xuyên phá.
- Có khả năng xuyên qua nhiều mục tiêu.
- Gây sát thương cao trên đường bay.
- Có thể phá giáp tùy cấp độ kỹ năng.

**F – Celestial Barrage:**
- Giải phóng loạt mũi tên cường hóa.
- Tấn công nhiều mục tiêu trong khu vực.
- Có hiệu ứng nguyên tố đặc biệt.
- Tiêu hao lượng lớn Tập Trung.

#### 5.1.5.5. Cơ chế đặc trưng – Hunter's Mark

Cung Thủ có khả năng đánh dấu mục tiêu để khai thác điểm yếu.

- Sử dụng Hunter's Mark để đánh dấu kẻ địch.
- Mục tiêu được đánh dấu hiển thị biểu tượng riêng.
- Tấn công mục tiêu được đánh dấu nhận thêm hiệu quả theo cấp kỹ năng.
- Đánh trúng điểm yếu có thể tạo thêm Tập Trung.
- Một số kỹ năng có thể tiêu hao dấu ấn để gây sát thương bổ sung.
- Giới hạn số lượng mục tiêu được đánh dấu cùng lúc.

Hunter's Mark không mặc định biến mọi đòn đánh thành chí mạng. Tỷ lệ chí mạng vẫn được tính theo hệ thống CRIT Rate và CRIT DMG chung.

#### 5.1.5.6. Animation và nhịp độ chiến đấu

- Bắn nhanh: 0.4–0.6 giây.
- Bắn cường hóa: 1–1.8 giây.
- Chuyển sang Aim Mode: 0.2–0.4 giây.
- Animation tập trung vào kéo dây cung, giữ tư thế ngắm, thả dây và phản lực sau khi bắn.
- Có animation riêng cho từng loại cung.
- Tốc độ ngắm và di chuyển giảm khi tích lực.
- Có animation riêng cho bắn trên không, bắn khi di chuyển và kỹ năng bắn diện rộng.

---

### 5.1.6. BẢNG SO SÁNH VÀ CÂN BẰNG 5 CLASS

| Tiêu chí | Fighter | Assassin | Mage | Swordsman | Archer |
|---|---|---|---|---|---|
| Vai trò | Cận chiến, chống chịu | Ám sát, cơ động | Phép thuật, diện rộng | Cận chiến, phản công | Tầm xa, chính xác |
| Tầm đánh | Gần | Gần | Xa | Gần | Rất xa |
| Tốc độ đánh | Trung bình | Rất nhanh | Trung bình | Nhanh | Nhanh |
| Sát thương đơn mục tiêu | Cao | Rất cao | Cao | Cao | Cao |
| Sát thương diện rộng | Trung bình | Thấp–Trung bình | Rất cao | Trung bình | Cao |
| Khả năng cơ động | Trung bình | Rất cao | Trung bình | Cao | Cao |
| Khả năng phòng thủ | Rất cao | Thấp | Thấp | Cao | Trung bình |
| Khống chế | Trung bình | Thấp | Cao | Trung bình | Trung bình |
| Tài nguyên | Chiến Ý | Ảnh Năng | Ma Lực | Kiếm Ý | Tập Trung |
| Thuộc tính chính | STR | AGI | INT | STR | DEX |
| Thuộc tính phụ | VIT | DEX | WIS | AGI | AGI |

Các chỉ số trong bảng là định hướng thiết kế, không phải thông số cân bằng cố định.

### 5.1.7. QUY TẮC CÂN BẰNG COMBAT

- Không để một class vượt trội tuyệt đối trong mọi tình huống.
- Mỗi class phải có ưu điểm và nhược điểm riêng.
- Sát thương đơn mục tiêu và sát thương diện rộng phải được cân bằng riêng.
- Các class cận chiến cần có công cụ tiếp cận mục tiêu.
- Các class tầm xa cần có cơ chế duy trì khoảng cách và giới hạn khi bị áp sát.
- Khả năng phòng thủ phải tương xứng với sát thương và độ cơ động.
- Không để khả năng né tránh hoặc Parry có thể duy trì vô hạn mà không có giới hạn phù hợp.
- CRIT Rate và CRIT DMG phải được tính theo hệ thống chỉ số chung.
- Không mặc định mọi kỹ năng của Assassin đều chí mạng.
- Kỹ năng diện rộng cần được kiểm soát theo số lượng mục tiêu trúng đòn.
- Boss phải có cơ chế chống khống chế và giới hạn hiệu quả của các kỹ năng đặc biệt.
- Kỹ năng mạnh phải có thời gian thi triển, hồi chiêu hoặc chi phí tài nguyên tương xứng.

### 5.1.8. QUẢN LÝ TÀI NGUYÊN CLASS

| Class | Tài nguyên | Tích lũy | Tiêu hao |
|---|---|---|---|
| Fighter | Chiến Ý (Battle Spirit) | Gây sát thương, chống chịu, Block và Parry | Kích hoạt trạng thái cường hóa |
| Assassin | Ảnh Năng (Shadow Energy) | Combo, đánh trúng mục tiêu, Perfect Dodge | Kỹ năng bóng tối, Shadow Execution |
| Mage | Ma Lực (Arcane Power) | Phép thuật trúng đích, phản ứng nguyên tố | Phép thuật nâng cao, Ultimate |
| Swordsman | Kiếm Ý (Sword Intent) | Combo, Parry, Perfect Dodge | Kiếm thuật đặc biệt, kỹ năng cường hóa |
| Archer | Tập Trung (Focus) | Bắn trúng mục tiêu, đánh trúng điểm yếu | Mũi tên cường hóa, kỹ năng đặc biệt |

Mỗi tài nguyên phải có:
- Giá trị tối đa.
- Giá trị khởi đầu.
- Tốc độ tích lũy.
- Tốc độ suy giảm nếu có.
- Chi phí của từng kỹ năng.
- Điều kiện kích hoạt trạng thái cường hóa.
- Hiệu ứng UI thể hiện trạng thái tài nguyên.
- Animation và VFX khi đạt ngưỡng tối đa.

Không sử dụng chung một quy tắc tích lũy và tiêu hao cho toàn bộ class.

### 5.1.9. YÊU CẦU TRIỂN KHAI TRONG UNITY

Xây dựng hệ thống combat theo hướng Component-Based Architecture, có khả năng mở rộng và không phụ thuộc cứng vào từng class.

#### 5.1.9.1. Các thành phần hệ thống

- `ClassCombatController`: Quản lý combat theo class.
- `FighterCombatController`: Quản lý chiến đấu của Fighter.
- `AssassinCombatController`: Quản lý chiến đấu của Assassin.
- `MageCombatController`: Quản lý chiến đấu của Mage.
- `SwordsmanCombatController`: Quản lý chiến đấu của Swordsman.
- `ArcherCombatController`: Quản lý chiến đấu của Archer.
- `ClassResourceSystem`: Quản lý tài nguyên class.
- `ComboSystem`: Quản lý chuỗi combo và nhánh combo.
- `SkillSystem`: Quản lý kỹ năng.
- `WeaponCombatSystem`: Quản lý chiến đấu theo loại vũ khí.
- `AnimationCombatController`: Đồng bộ animation và trạng thái combat.
- `HitboxSystem`: Quản lý vùng gây sát thương.
- `DamageSystem`: Tính toán sát thương.
- `CooldownSystem`: Quản lý thời gian hồi chiêu.
- `TargetingSystem`: Quản lý mục tiêu và khóa mục tiêu.
- `DefenseSystem`: Quản lý Block, Parry và Dodge.
- `StatusEffectSystem`: Quản lý hiệu ứng trạng thái và hiệu ứng nguyên tố.

#### 5.1.9.2. Dữ liệu ScriptableObject

Sử dụng ScriptableObject để lưu trữ dữ liệu:

- `ClassData`: Thông tin class.
- `ComboData`: Dữ liệu chuỗi combo.
- `SkillData`: Dữ liệu kỹ năng.
- `WeaponCombatData`: Thông tin combat của vũ khí.
- `ClassResourceData`: Dữ liệu tài nguyên class.
- `AnimationData`: Dữ liệu animation.
- `DamageData`: Hệ số sát thương.
- `CooldownData`: Thời gian hồi chiêu.
- `StatusEffectData`: Dữ liệu hiệu ứng trạng thái.

#### 5.1.9.3. Animation và Input

- Sử dụng Animator Controller và Blend Tree phù hợp cho từng class.
- Tạo Animation State riêng cho từng chuỗi combo.
- Sử dụng Animation Event hoặc hệ thống đồng bộ tương đương để xác định thời điểm kích hoạt hitbox.
- Hỗ trợ Combo Input Buffer để ghi nhận thao tác tiếp theo trong thời gian cho phép.
- Hỗ trợ Animation Cancel có điều kiện.
- Đồng bộ chính xác animation, hitbox, sát thương và VFX.
- Tái sử dụng animation cơ bản khi phù hợp, nhưng không dùng chung toàn bộ animation tấn công giữa các class.
- Thiết kế Input riêng cho từng hành động nhưng duy trì quy tắc điều khiển thống nhất.

#### 5.1.9.4. Yêu cầu kiểm thử

- Kiểm tra toàn bộ chuỗi combo của từng class.
- Kiểm tra chuyển đổi giữa đánh thường, đánh nặng và kỹ năng.
- Kiểm tra chuyển đổi giữa các trạng thái chiến đấu.
- Kiểm tra tài nguyên khi sử dụng kỹ năng.
- Kiểm tra khả năng hủy animation bằng Dodge hoặc Dash.
- Kiểm tra sát thương trên mục tiêu đơn và nhiều mục tiêu.
- Kiểm tra hiệu quả khi đối đầu Boss.
- Kiểm tra tương tác giữa sát thương vật lý, phép thuật và nguyên tố.
- Kiểm tra CRIT Rate và CRIT DMG.
- Kiểm tra kỹ năng gây sát thương nhiều lần.
- Kiểm tra giới hạn tài nguyên và thời gian hồi chiêu.
- Đảm bảo không có class nào vượt trội tuyệt đối trong mọi tình huống.

Các thông số thời gian, sát thương và tài nguyên trong tài liệu là giá trị khởi tạo để Prototype và Playtest. Phải điều chỉnh dựa trên dữ liệu kiểm thử thực tế trước khi chốt cân bằng.


Thiết kế tối thiểu 4 kỹ năng cho mỗi nguyên tố.

Ví dụ:

**FIRE:**

- Fireball: Bắn cầu lửa.
- Flame Wave: Sóng lửa diện rộng.
- Meteor Fall: Triệu hồi thiên thạch.
- Infernal Dragon: Rồng lửa khổng lồ.

**ICE:**

- Frost Lance.
- Ice Storm.
- Crystal Prison.
- Absolute Zero.

**LIGHTNING:**

- Thunder Bolt.
- Chain Lightning.
- Thunder Cage.
- Divine Judgment.

Ultimate phải có:

- Casting animation.
- Screen flash có kiểm soát.
- Camera shake.
- VFX nhiều lớp.
- Impact frame.
- Shockwave.
- Explosion.
- Damage calculation.
- Recovery animation.

Các kỹ năng phải hoạt động trong không gian 3D, có hướng thi triển, khoảng cách, phạm vi tác động và khả năng tương tác với địa hình.

---

# 6. YÊU CẦU VFX – ƯU TIÊN CAO NHẤT

Đây là phần quan trọng nhất của dự án.

Không sử dụng những hiệu ứng đơn giản chỉ gồm một vài Particle System mặc định.

Hãy xây dựng VFX theo hướng AAA-inspired.

Mỗi phép thuật phải được cấu thành từ nhiều lớp:

LAYER 1 – CORE:

- Main magical energy.
- Core glow.
- Energy sphere.
- Animated texture.

LAYER 2 – SHAPE:

- Magic circle.
- Arcane symbols.
- Runes.
- Geometric patterns.
- Rotating rings.

LAYER 3 – PARTICLES:

- Magical sparks.
- Energy fragments.
- Glowing particles.
- Trails.
- Floating embers.

LAYER 4 – ENERGY:

- Lightning arcs.
- Energy beams.
- Shockwaves.
- Distortion effects.

LAYER 5 – IMPACT:

- Flash.
- Explosion.
- Ground cracks.
- Debris.
- Radial energy burst.

LAYER 6 – ATMOSPHERE:

- Bloom.
- Fog.
- Volumetric-inspired lighting.
- Ambient particles.
- Background illumination.

Yêu cầu kỹ thuật:

- Shader Graph hoặc Custom Shader phù hợp với Render Pipeline.
- Procedural effects khi thích hợp.
- UV animation.
- Dissolve shader.
- Fresnel glow.
- Distortion.
- Additive blending.
- Gradient animation.
- Particle trails.
- GPU-friendly particle effects.

Magic Circle phải có:

- Nhiều vòng hình học.
- Rune symbols.
- Rotation animation.
- Pulsing glow.
- Scale animation.
- Inner energy core.
- Biến đổi hình dạng theo nguyên tố.

VFX phải được đặt và định hướng chính xác trong không gian 3D.

Ví dụ:

- Magic Circle có thể xuất hiện dưới chân nhân vật.
- Magic Circle có thể xuất hiện trước mặt khi thi triển phép.
- Projectile có quỹ đạo 3D.
- Explosion có bán kính và độ cao thực tế.
- Ground cracks phải bám theo địa hình.
- Lightning có thể nối giữa nhiều mục tiêu.
- Energy Beam phải có hướng và độ dài phù hợp.

Không để các hiệu ứng che khuất hoàn toàn nhân vật và gameplay.

---

# 7. MONSTER SYSTEM – HỆ THỐNG QUÁI VẬT

## ARCANE CHRONICLES – EPIC FANTASY 3D MAGIC RPG

---

## 7.1. TỔNG QUAN HỆ THỐNG

Monster System là hệ thống quản lý toàn bộ quái vật thù địch xuất hiện trong thế giới Elyndor, ngoại trừ Boss và World Boss.

Hệ thống chịu trách nhiệm quản lý:

- Phân loại và chủng loài quái vật.
- Chỉ số và cấp độ quái vật.
- Nguyên tố và khả năng kháng nguyên tố.
- AI và hành vi chiến đấu.
- Kỹ năng và cơ chế tấn công.
- Khu vực sinh sống và môi trường xuất hiện.
- Spawn và Respawn.
- Phần thưởng và vật phẩm rơi ra.
- Tương tác giữa quái vật và người chơi.
- Animation, VFX và Audio.
- Giao diện thông tin và Monster Codex.
- Hiệu năng và tối ưu số lượng quái vật.

**Mục tiêu thiết kế:**

Mỗi quái vật phải có ngoại hình, hành vi, phong cách chiến đấu và đặc điểm riêng. Quái vật không chỉ là mục tiêu để người chơi tiêu diệt mà còn là một phần của hệ sinh thái trong thế giới Elyndor.

---

## 7.2. PHÂN LOẠI QUÁI VẬT

### 7.2.1. Phân loại theo cấp độ

#### Normal Monster – Quái Thường

- Có HP và sát thương thấp đến trung bình.
- AI đơn giản, dễ nhận biết hành vi.
- Thường xuất hiện theo nhóm hoặc tuần tra trong khu vực.
- Có bộ kỹ năng cơ bản.
- Là nguồn cung cấp EXP và nguyên liệu phổ biến.

#### Elite Monster – Quái Tinh Anh

- Mạnh hơn quái thường.
- Có HP, ATK và khả năng phòng thủ cao hơn.
- Sở hữu nhiều kỹ năng chiến đấu.
- Có thể sở hữu kháng nguyên tố hoặc hiệu ứng đặc biệt.
- Có khả năng sử dụng kỹ năng kết hợp.
- Có tỷ lệ rơi vật phẩm tốt hơn quái thường.

#### Advanced Monster – Quái Cao Cấp

- Xuất hiện tại khu vực nguy hiểm hoặc vùng cấp cao.
- Có bộ kỹ năng phức tạp.
- Có nhiều hành vi chiến đấu khác nhau.
- Có thể triệu hồi quái nhỏ hoặc tạo vùng nguy hiểm.
- Có khả năng thay đổi chiến thuật tùy theo tình huống.

#### Rare Monster – Quái Hiếm

- Xuất hiện ngẫu nhiên hoặc tại những địa điểm đặc biệt.
- Có ngoại hình, màu sắc và hiệu ứng riêng.
- Có thể là biến thể đặc biệt của quái vật thông thường.
- Có chỉ số hoặc kỹ năng khác biệt.
- Có bảng phần thưởng riêng.
- Có tỷ lệ xuất hiện thấp.

**Lưu ý:** Normal, Elite, Advanced và Rare là các cấp phân loại quái vật, không phải Boss. Tất cả vẫn sử dụng hệ thống AI và chiến đấu thông thường.

---

## 7.3. PHÂN LOẠI THEO CHỦNG LOÀI

### 7.3.1. Beast – Dã Thú

Sinh vật có hình dạng động vật, thường sở hữu tốc độ cao và bản năng săn mồi.

Ví dụ:

- Wolf – Sói.
- Dire Wolf – Sói Khổng Lồ.
- Bear – Gấu.
- Shadow Panther – Báo Bóng Tối.
- Flame Hound – Chó Săn Hỏa.
- Frost Lynx – Linh Miêu Băng.

Đặc điểm:

- Tấn công bằng móng vuốt, răng và cơ thể.
- Có khả năng truy đuổi.
- Một số loài săn mồi theo đàn.
- Có thể phục kích hoặc bỏ chạy.

### 7.3.2. Demon – Ác Ma

Sinh vật đến từ Ma Giới hoặc được hình thành từ năng lượng hắc ám.

Ví dụ:

- Lesser Demon – Tiểu Ác Ma.
- Abyssal Fiend – Ác Ma Vực Thẳm.
- Shadow Stalker – Kẻ Săn Bóng Tối.
- Hellspawn – Sinh Vật Địa Ngục.
- Corrupted Imp – Tiểu Quỷ Tha Hóa.

Đặc điểm:

- Sử dụng năng lượng Hắc Ám.
- Có khả năng nguyền rủa.
- Có thể dịch chuyển hoặc sử dụng phép thuật.
- Một số loài có khả năng triệu hồi sinh vật hỗ trợ.

### 7.3.3. Undead – Vong Linh

Những sinh vật đã chết nhưng được hồi sinh bằng ma thuật hoặc năng lượng nguyền rủa.

Ví dụ:

- Skeleton – Bộ Xương.
- Zombie – Xác Sống.
- Ghost – Hồn Ma.
- Wraith – Oán Linh.
- Death Knight – Kỵ Sĩ Tử Vong.
- Lich Servant – Tôi Tớ Lich.

Đặc điểm:

- Có khả năng kháng một số hiệu ứng sinh học.
- Một số loài miễn nhiễm với độc tố.
- Có thể xuất hiện theo nhóm.
- Có thể hồi sinh hoặc tái tạo nếu sở hữu kỹ năng tương ứng.

### 7.3.4. Elemental – Nguyên Tố

Sinh vật được hình thành từ năng lượng nguyên tố.

Ví dụ:

- Fire Elemental – Nguyên Tố Hỏa.
- Ice Elemental – Nguyên Tố Băng.
- Lightning Elemental – Nguyên Tố Lôi.
- Earth Elemental – Nguyên Tố Thổ.
- Wind Elemental – Nguyên Tố Phong.
- Water Elemental – Nguyên Tố Thủy.

Đặc điểm:

- Sở hữu nguyên tố đặc trưng.
- Có khả năng tạo hiệu ứng nguyên tố.
- Có kháng hoặc miễn nhiễm với một số loại sát thương.
- Có thể tương tác với các phản ứng nguyên tố.

### 7.3.5. Construct – Cơ Giới

Sinh vật nhân tạo được tạo ra bằng ma thuật, công nghệ hoặc di tích cổ đại.

Ví dụ:

- Stone Golem – Người Đá.
- Iron Golem – Người Sắt.
- Arcane Guardian – Hộ Vệ Ma Thuật.
- Ancient Sentinel – Vệ Binh Cổ Đại.
- Crystal Automaton – Cỗ Máy Pha Lê.

Đặc điểm:

- Có lớp giáp hoặc cơ chế phòng thủ.
- Di chuyển theo quy luật.
- Có thể sử dụng vũ khí tích hợp.
- Một số loài có điểm yếu là lõi năng lượng.

### 7.3.6. Plant – Thực Vật

Sinh vật thực vật bị biến đổi bởi ma thuật hoặc năng lượng nguyên tố.

Ví dụ:

- Thorn Beast – Thú Gai.
- Treant – Cổ Thụ.
- Carnivorous Flower – Hoa Ăn Thịt.
- Vine Crawler – Dây Leo Săn Mồi.
- Poisonous Mushroom – Nấm Độc.

Đặc điểm:

- Có khả năng ngụy trang.
- Tấn công bằng gai, dây leo hoặc độc tố.
- Có thể trói chân người chơi.
- Một số loài có khả năng hồi phục.

### 7.3.7. Insect – Côn Trùng

Các sinh vật côn trùng có kích thước lớn hoặc bị biến dị.

Ví dụ:

- Giant Spider – Nhện Khổng Lồ.
- Poison Scorpion – Bọ Cạp Độc.
- Swarm Beetle – Bọ Cánh Cứng.
- Venomous Wasp – Ong Độc.
- Crystal Mantis – Bọ Ngựa Pha Lê.

Đặc điểm:

- Di chuyển nhanh.
- Có thể bay, bò hoặc leo tường.
- Một số loài tấn công theo đàn.
- Có thể sử dụng độc tố hoặc tơ nhện.

### 7.3.8. Humanoid – Nhân Hình

Các sinh vật có cấu trúc cơ thể gần giống con người.

Ví dụ:

- Goblin – Yêu Tinh.
- Orc – Quỷ Nhân.
- Troll – Quỷ Khổng Lồ.
- Dark Cultist – Tín Đồ Hắc Ám.
- Corrupted Knight – Kỵ Sĩ Tha Hóa.

Đặc điểm:

- Có thể sử dụng vũ khí.
- Có khả năng phối hợp nhóm.
- Có thể sử dụng kỹ năng chiến đấu.
- Một số loài có khả năng phòng thủ hoặc hỗ trợ đồng loại.

### 7.3.9. Aberration – Dị Thể

Những sinh vật đột biến do năng lượng hỗn loạn hoặc ảnh hưởng của Astral Cataclysm.

Ví dụ:

- Void Crawler – Sinh Vật Bò Trườn Hư Không.
- Flesh Horror – Dị Thể Huyết Nhục.
- Mutated Beast – Dã Thú Đột Biến.
- Rift Stalker – Kẻ Săn Khe Nứt.
- Chaos Spawn – Sinh Vật Hỗn Mang.

Đặc điểm:

- Ngoại hình dị dạng.
- Có hành vi khó đoán.
- Có thể thay đổi hình dạng hoặc trạng thái.
- Sở hữu kỹ năng bất thường.

### 7.3.10. Aquatic – Thủy Sinh

Sinh vật sống dưới nước hoặc tại các khu vực ngập nước.

Ví dụ:

- Sea Serpent – Hải Xà.
- Abyssal Fish – Cá Vực Sâu.
- Water Lurker – Kẻ Rình Rập Dưới Nước.
- Coral Beast – Thú San Hô.
- Deep Sea Crawler – Sinh Vật Bò Trườn Biển Sâu.

Đặc điểm:

- Có khả năng bơi.
- Có thể phục kích từ dưới nước.
- Sử dụng kỹ năng Thủy hoặc các nguyên tố liên quan.
- Có thể gây hiệu ứng làm chậm hoặc đẩy lùi.

### 7.3.11. Dragonkin – Long Duệ

Những sinh vật mang đặc tính hoặc huyết thống của loài rồng.

Ví dụ:

- Drake – Tiểu Long.
- Wyvern – Long Thú.
- Dragonling – Ấu Long.
- Wyrm – Long Xà.
- Lesser Draconic Beast – Dã Thú Long Tộc.

Đặc điểm:

- Có thể sở hữu nguyên tố.
- Có lớp vảy bảo vệ.
- Một số loài có khả năng bay.
- Có thể sử dụng hơi thở nguyên tố.

---

## 7.4. HỆ THỐNG NGUYÊN TỐ QUÁI VẬT

Mỗi quái vật có thể sở hữu một hoặc nhiều nguyên tố.

### 7.4.1. Danh sách nguyên tố

| Nguyên tố | Tên tiếng Anh | Đặc điểm |
|---|---|---|
| Hỏa | Fire | Thiêu đốt, sát thương theo thời gian |
| Băng | Ice | Làm chậm, đóng băng |
| Mộc | Wood | Trói chân, hồi phục, độc tố thực vật |
| Thủy | Water | Đẩy lùi, làm ướt, tạo vùng nước |
| Lôi | Lightning | Điện giật, tấn công nhanh |
| Phong | Wind | Hất tung, lốc xoáy, cơ động |
| Thổ | Earth | Phòng thủ, giáp đá, địa chấn |
| Quang | Light | Quang năng, thanh tẩy |
| Hắc Ám | Darkness | Nguyền rủa, hút năng lượng |

### 7.4.2. Biến thể nguyên tố

Một chủng loài có thể sở hữu nhiều biến thể nguyên tố khác nhau.

Ví dụ:

- Fire Goblin – Goblin Hỏa.
- Ice Wolf – Sói Băng.
- Thunder Spider – Nhện Lôi.
- Earth Golem – Người Đá Thổ.
- Dark Skeleton – Bộ Xương Hắc Ám.
- Light Phantom – Bóng Ma Quang.
- Poisonous Treant – Cổ Thụ Độc.
- Abyssal Bat – Dơi Vực Sâu.

### 7.4.3. Quái vật đa nguyên tố

Một số quái vật hiếm có thể sở hữu hai hoặc nhiều nguyên tố.

Ví dụ:

- Fire + Wind: tạo ra đòn tấn công lốc lửa.
- Ice + Water: tạo vùng nước đóng băng.
- Lightning + Water: lan truyền điện trong vùng nước.
- Earth + Fire: tạo lớp giáp dung nham.
- Darkness + Ice: tạo vùng băng hắc ám.

Quái vật đa nguyên tố có thể sử dụng những phản ứng tương ứng trong hệ thống Elemental Reaction.

---

## 7.5. HỆ THỐNG CHỈ SỐ QUÁI VẬT

### 7.5.1. Chỉ số cơ bản

| Chỉ số | Ý nghĩa |
|---|---|
| HP | Điểm sinh lực |
| ATK | Sát thương vật lý |
| MATK | Sát thương phép thuật |
| DEF | Phòng thủ vật lý |
| MDEF | Phòng thủ phép thuật |
| SPD | Tốc độ di chuyển |
| ASPD | Tốc độ tấn công |
| ACC | Độ chính xác |
| EVA | Khả năng né tránh |
| CRIT Rate | Tỷ lệ chí mạng |
| CRIT DMG | Sát thương chí mạng |
| PEN | Xuyên phòng thủ |
| Stagger RES | Kháng mất thăng bằng |
| Elemental RES | Kháng nguyên tố |

### 7.5.2. Chỉ số đặc biệt

- Aggro Range: phạm vi phát hiện mục tiêu.
- Attack Range: phạm vi tấn công.
- Detection Range: phạm vi nhận biết người chơi.
- Chase Range: phạm vi truy đuổi.
- Leash Range: giới hạn rời khỏi khu vực sinh sống.
- Respawn Time: thời gian hồi sinh.
- EXP Reward: lượng kinh nghiệm nhận được.
- Drop Rate: tỷ lệ rơi vật phẩm.
- Attack Cooldown: thời gian chờ giữa các đòn đánh.
- Skill Cooldown: thời gian hồi kỹ năng.

### 7.5.3. Công thức tăng chỉ số theo cấp độ

Có thể sử dụng công thức:

`Stat(L) = BaseStat * (1 + GrowthRate)^(L - 1)`

Trong đó:

- BaseStat: chỉ số ban đầu.
- GrowthRate: tỷ lệ tăng trưởng.
- L: cấp độ quái vật.

Mỗi chủng loài và cấp phân loại cần có hệ số tăng trưởng riêng.

Không nên chỉ tăng HP và ATK để tạo độ khó. Quái vật cấp cao cần có hành vi, kỹ năng hoặc cơ chế chiến đấu khác biệt.

---

## 7.6. HỆ THỐNG AI – HÀNH VI QUÁI VẬT

### 7.6.1. Các trạng thái AI

#### IDLE – Nghỉ Ngơi

- Đứng yên.
- Thực hiện hoạt ảnh sinh hoạt.
- Quan sát môi trường.
- Chờ sự kiện hoặc mục tiêu xuất hiện.

#### PATROL – Tuần Tra

- Di chuyển trong khu vực sinh sống.
- Đi theo các điểm tuần tra.
- Thay đổi hướng di chuyển.
- Có thể tương tác với quái vật cùng loài.

#### DETECT – Phát Hiện

- Nhận biết người chơi.
- Kiểm tra khoảng cách.
- Kiểm tra tầm nhìn.
- Kiểm tra âm thanh hoặc các yếu tố môi trường.
- Chuyển sang trạng thái cảnh giác.

#### CHASE – Truy Đuổi

- Tiếp cận người chơi.
- Tìm đường bằng hệ thống Navigation.
- Duy trì khoảng cách phù hợp với loại quái vật.
- Chuyển sang trạng thái chiến đấu khi đủ điều kiện.

#### COMBAT – Chiến Đấu

- Sử dụng đòn đánh cơ bản.
- Sử dụng kỹ năng.
- Né tránh hoặc phòng thủ.
- Thay đổi chiến thuật.
- Phối hợp với quái vật khác nếu được hỗ trợ.

#### RETURN – Trở Về

- Kích hoạt khi người chơi vượt quá giới hạn truy đuổi.
- Quái vật quay về khu vực sinh sống.
- Khôi phục vị trí ban đầu.
- Có thể hồi phục HP theo cấu hình.

#### DEATH – Bị Tiêu Diệt

- Phát hoạt ảnh chết.
- Xử lý phần thưởng.
- Tạo vật phẩm rơi.
- Xóa hoặc đưa đối tượng vào Object Pooling.

### 7.6.2. Các trạng thái bổ sung

- Flee: bỏ chạy khi HP thấp.
- Guard: bảo vệ khu vực.
- Alert: cảnh báo các quái vật khác.
- Search: tìm kiếm mục tiêu vừa mất dấu.
- Call Reinforcement: gọi quái vật hỗ trợ.
- Retreat: rút lui để hồi phục nếu loài đó có cơ chế hồi máu.

### 7.6.3. Hành vi theo chủng loài

| Chủng loài | Hành vi đặc trưng |
|---|---|
| Beast | Săn mồi, lao tới, cắn, truy đuổi |
| Demon | Phép thuật, nguyền rủa, dịch chuyển |
| Undead | Di chuyển chậm, tấn công theo nhóm |
| Elemental | Tấn công nguyên tố, tạo vùng nguy hiểm |
| Construct | Tuần tra, phòng thủ, tấn công theo quy luật |
| Plant | Ngụy trang, phục kích, trói chân |
| Insect | Bay, bò, bao vây mục tiêu |
| Humanoid | Phối hợp nhóm, sử dụng vũ khí |
| Aberration | Hành vi khó đoán, biến đổi trạng thái |
| Aquatic | Bơi, phục kích, tấn công dưới nước |
| Dragonkin | Lao tới, tấn công nguyên tố, bay nếu phù hợp |

---

## 7.7. HỆ THỐNG KỸ NĂNG QUÁI VẬT

Mỗi quái vật có thể sở hữu từ 1–5 kỹ năng tùy theo cấp phân loại và vai trò chiến đấu.

### 7.7.1. Phân loại kỹ năng

| Loại kỹ năng | Mô tả |
|---|---|
| Basic Attack | Đòn đánh cơ bản |
| Heavy Attack | Đòn đánh mạnh |
| Charge Attack | Lao tới tấn công |
| Ranged Attack | Tấn công từ xa |
| AoE Attack | Tấn công diện rộng |
| Summon | Triệu hồi sinh vật hỗ trợ |
| Buff | Tăng sức mạnh bản thân |
| Debuff | Làm suy yếu mục tiêu |
| Elemental Attack | Tấn công nguyên tố |
| Defensive Skill | Phòng thủ, tạo giáp |
| Mobility Skill | Di chuyển nhanh, nhảy hoặc bay |
| Special Attack | Kỹ năng đặc biệt của chủng loài |

### 7.7.2. Ví dụ bộ kỹ năng

#### Fire Wolf – Sói Hỏa

- Bite: Cắn mục tiêu.
- Flame Dash: Lao tới với vệt lửa.
- Burning Roar: Gầm tạo vùng lửa xung quanh.
- Fire Claw: Cào gây sát thương Hỏa.

#### Ice Golem – Người Đá Băng

- Ice Punch: Đấm bằng nắm đấm băng.
- Frost Wave: Tạo sóng băng phía trước.
- Ice Armor: Tạo giáp băng.
- Frozen Ground: Tạo vùng mặt đất đóng băng.

#### Shadow Assassin – Sát Thủ Bóng Tối

- Shadow Slash: Chém bằng năng lượng Hắc Ám.
- Dark Step: Dịch chuyển một khoảng ngắn.
- Phantom Clone: Tạo phân thân đánh lạc hướng.
- Curse Mark: Đánh dấu mục tiêu bằng nguyền rủa.

---

## 7.8. HỆ THỐNG KHU VỰC SINH SỐNG

Mỗi chủng loài có khu vực xuất hiện phù hợp với môi trường, cấp độ và nguyên tố.

### 7.8.1. Ashen Kingdom – Vương Quốc Tro Tàn

Môi trường:

- Núi lửa.
- Vùng đất dung nham.
- Rừng cháy.
- Tàn tích cổ đại.

Quái vật:

- Fire Wolf – Sói Hỏa.
- Flame Goblin – Goblin Hỏa.
- Lava Slime – Slime Dung Nham.
- Ashen Skeleton – Bộ Xương Tro Tàn.
- Magma Golem – Người Đá Dung Nham.

### 7.8.2. Frozen Abyss – Vực Sâu Băng Giá

Môi trường:

- Sông băng.
- Hang động băng.
- Núi tuyết.
- Vực sâu đóng băng.

Quái vật:

- Frost Wolf – Sói Băng.
- Ice Spider – Nhện Băng.
- Frozen Wraith – Oán Linh Băng.
- Ice Golem – Người Đá Băng.
- Snow Harpy – Harpy Tuyết.

### 7.8.3. Stormspire Temple – Thánh Điện Bão Tố

Môi trường:

- Núi cao.
- Thánh điện cổ.
- Khu vực giông bão.
- Đảo nổi.

Quái vật:

- Thunder Hawk – Ưng Lôi.
- Storm Harpy – Harpy Bão Tố.
- Lightning Elemental – Nguyên Tố Lôi.
- Wind Stalker – Kẻ Săn Phong.
- Thunder Construct – Cơ Giới Lôi.

### 7.8.4. Abyssal Sanctum – Thánh Điện Vực Thẳm

Môi trường:

- Vực thẳm.
- Tàn tích bị tha hóa.
- Hang động hắc ám.
- Khe nứt không gian.

Quái vật:

- Shadow Stalker – Kẻ Săn Bóng Tối.
- Abyssal Crawler – Sinh Vật Bò Trườn Vực Thẳm.
- Dark Phantom – Bóng Ma Hắc Ám.
- Void Aberration – Dị Thể Hư Không.
- Corrupted Knight – Kỵ Sĩ Tha Hóa.

### 7.8.5. Các khu vực bổ sung

- Ancient Forest: quái Mộc, Thủy và côn trùng.
- Sunken Ruins: quái Thủy, Dị Thể và Vong Linh.
- Sacred Highlands: quái Quang và Long Duệ.
- Forgotten Catacombs: Bộ Xương, Xác Sống và quái Hắc Ám.

---

## 7.9. HỆ THỐNG SPAWN VÀ RESPAWN

### 7.9.1. Spawn System

Quản lý việc xuất hiện quái vật trong thế giới.

Các hình thức xuất hiện:

- Fixed Spawn: xuất hiện tại vị trí cố định.
- Random Spawn: xuất hiện ngẫu nhiên trong vùng cho phép.
- Group Spawn: xuất hiện theo nhóm.
- Wave Spawn: xuất hiện theo từng đợt.
- Conditional Spawn: xuất hiện khi đáp ứng điều kiện.
- Event Spawn: xuất hiện trong sự kiện thế giới.
- Rare Spawn: xuất hiện với tỷ lệ thấp.

### 7.9.2. Respawn System

- Quái vật hồi sinh sau một khoảng thời gian.
- Mỗi loài có thời gian hồi sinh riêng.
- Có thể giới hạn số lượng quái trong một khu vực.
- Không hồi sinh ngay sát vị trí người chơi.
- Có thể thay đổi số lượng quái theo thời gian hoặc sự kiện thế giới.
- Có thể cấu hình bật hoặc tắt hồi sinh cho từng loài.

### 7.9.3. Monster Population

Quản lý mật độ quái vật theo khu vực:

- Khu vực an toàn: không có hoặc rất ít quái.
- Khu vực cấp thấp: mật độ thấp.
- Khu vực cấp trung: mật độ trung bình.
- Khu vực nguy hiểm: mật độ cao.
- Khu vực đặc biệt: có quái hiếm và quái tinh anh.

---

## 7.10. HỆ THỐNG PHẦN THƯỞNG VÀ DROP ITEM

### 7.10.1. Phần thưởng cơ bản

- EXP: kinh nghiệm.
- Gold: tiền tệ.
- Monster Core: lõi quái vật.
- Monster Essence: tinh chất quái vật.
- Monster Materials: nguyên liệu chế tạo.
- Equipment: trang bị.
- Consumables: vật phẩm tiêu hao.
- Elemental Materials: nguyên liệu nguyên tố.

### 7.10.2. Độ hiếm vật phẩm

| Độ hiếm | Tên | Màu sắc |
|---|---|---|
| Common | Thông Thường | Xám |
| Uncommon | Không Phổ Biến | Xanh Lá |
| Rare | Hiếm | Xanh Dương |
| Epic | Sử Thi | Tím |
| Legendary | Huyền Thoại | Vàng |
| Mythic | Thần Thoại | Đỏ |

### 7.10.3. Drop Table

Mỗi quái vật có bảng rơi vật phẩm riêng.

- Guaranteed Drop: vật phẩm chắc chắn rơi.
- Random Drop: vật phẩm ngẫu nhiên.
- Rare Drop: vật phẩm có tỷ lệ thấp.
- Elite Drop: phần thưởng đặc biệt của quái tinh anh.
- Elemental Drop: nguyên liệu tương ứng với nguyên tố.

Tỷ lệ rơi vật phẩm cần được cân bằng theo cấp độ, độ hiếm và độ khó của quái vật.

---

## 7.11. HỆ THỐNG TƯƠNG TÁC VỚI NGƯỜI CHƠI

Quái vật phải phản ứng với các hành động chiến đấu của người chơi.

| Tình huống | Phản ứng |
|---|---|
| Người chơi đến gần | Phát hiện và chuyển trạng thái |
| Người chơi tấn công | Nhận sát thương và phản công |
| Bị đánh chí mạng | Phát hoạt ảnh trúng đòn mạnh |
| Bị đánh liên tục | Có thể bị Stagger |
| Bị phá giáp | Mất trạng thái phòng thủ |
| Bị đóng băng | Giảm hoặc mất khả năng di chuyển tạm thời |
| Bị thiêu đốt | Nhận sát thương theo thời gian |
| Bị hất tung | Chuyển sang trạng thái trên không |
| HP thấp | Có thể bỏ chạy hoặc phòng thủ |
| Bị tiêu diệt | Xử lý Drop và EXP |

### 7.11.1. Hit Reaction

Các phản ứng khi nhận đòn:

- Light Hit: phản ứng trúng đòn nhẹ.
- Heavy Hit: phản ứng trúng đòn mạnh.
- Knockback: bị đẩy lùi.
- Knockdown: ngã xuống.
- Launch: bị hất tung.
- Stagger: mất thăng bằng.
- Break: phá vỡ lớp giáp.
- Death: hoạt ảnh bị tiêu diệt.

Quái vật Elite và Advanced có thể có khả năng kháng một số hiệu ứng khống chế, nhưng vẫn cần có phản hồi rõ ràng khi bị người chơi tấn công.

### 7.11.2. Elemental Interaction

Quái vật phải tương tác với hệ thống nguyên tố của người chơi.

- Nhận sát thương từ các nguyên tố.
- Có thể sở hữu kháng hoặc yếu điểm nguyên tố.
- Có thể bị áp dụng hiệu ứng trạng thái.
- Có thể kích hoạt phản ứng giữa các nguyên tố.
- Có thể có cơ chế miễn nhiễm đối với một số hiệu ứng nhất định.

Không nên tạo miễn nhiễm tuyệt đối cho quá nhiều quái vật vì điều này làm giảm tính linh hoạt trong chiến đấu.

---

## 7.12. GIAO DIỆN THÔNG TIN QUÁI VẬT

### 7.12.1. Monster Health Bar

Khi người chơi khóa mục tiêu hoặc tấn công quái vật, hiển thị:

- Tên quái vật.
- Cấp độ.
- Chủng loài.
- Cấp phân loại.
- Thanh HP.
- Biểu tượng nguyên tố.
- Hiệu ứng trạng thái.
- Thanh Stagger hoặc Armor nếu có.

### 7.12.2. Monster Codex – Bách Khoa Quái Vật

Hệ thống lưu trữ thông tin những loài quái vật mà người chơi đã gặp.

Thông tin mỗi quái vật:

- Tên và hình ảnh.
- Chủng loài.
- Nguyên tố.
- Khu vực sinh sống.
- Cấp độ thường xuất hiện.
- Điểm yếu.
- Kháng nguyên tố.
- Kỹ năng đã quan sát.
- Nguyên liệu có thể thu thập.
- Số lượng đã tiêu diệt.

Có thể mở khóa thông tin nâng cao bằng cách quan sát hoặc đánh bại quái vật nhiều lần.

---

## 7.13. ANIMATION VÀ VFX

### 7.13.1. Animation

Mỗi quái vật cần có các nhóm Animation phù hợp với cấu trúc cơ thể:

- Idle.
- Walk.
- Run.
- Patrol.
- Alert.
- Attack.
- Heavy Attack.
- Skill Cast.
- Hit Reaction.
- Stagger.
- Knockback.
- Knockdown.
- Get Up.
- Death.
- Special Animation.

Các loài bay, bò, bơi hoặc có nhiều chân cần có bộ Animation riêng.

### 7.13.2. VFX

- Elemental Aura: hào quang nguyên tố.
- Spawn Effect: hiệu ứng xuất hiện.
- Attack Effect: hiệu ứng tấn công.
- Skill Effect: hiệu ứng kỹ năng.
- Hit Effect: hiệu ứng nhận sát thương.
- Death Effect: hiệu ứng biến mất.
- Buff/Debuff Effect: hiệu ứng trạng thái.
- Rare Monster Aura: hiệu ứng nhận diện quái hiếm.

VFX cần phù hợp với hình dạng, kích thước, nguyên tố và phong cách của từng chủng loài.

### 7.13.3. Audio

- Idle Sound: âm thanh sinh hoạt.
- Movement Sound: âm thanh di chuyển.
- Detection Sound: âm thanh phát hiện mục tiêu.
- Attack Sound: âm thanh tấn công.
- Skill Sound: âm thanh kỹ năng.
- Hit Sound: âm thanh nhận sát thương.
- Death Sound: âm thanh khi bị tiêu diệt.
- Ambient Sound: âm thanh môi trường đặc trưng.

---

## 7.14. KIẾN TRÚC CODE UNITY

Thiết kế theo hướng Component-Based Architecture và ScriptableObject để dễ mở rộng số lượng quái vật.

### 7.14.1. Các hệ thống chính

| System | Chức năng |
|---|---|
| MonsterManager | Quản lý quái vật |
| MonsterData | Dữ liệu quái vật |
| MonsterSpawner | Sinh quái vật |
| MonsterAI | Điều khiển AI |
| MonsterStateMachine | Quản lý trạng thái |
| MonsterMovement | Di chuyển |
| MonsterCombat | Chiến đấu |
| MonsterSkillSystem | Kỹ năng |
| MonsterElementSystem | Nguyên tố |
| MonsterHealth | HP và trạng thái sống |
| MonsterDamage | Nhận và xử lý sát thương |
| MonsterDropSystem | Rơi vật phẩm |
| MonsterLootTable | Bảng phần thưởng |
| MonsterRespawnSystem | Hồi sinh |
| MonsterDetection | Phát hiện mục tiêu |
| MonsterGroupSystem | AI theo nhóm |
| MonsterVFX | Hiệu ứng |
| MonsterAnimation | Animation |
| MonsterAudio | Âm thanh |
| MonsterCodex | Bách khoa quái vật |

### 7.14.2. ScriptableObject

Các dữ liệu cần thiết:

- MonsterData
- MonsterStatData
- MonsterAIData
- MonsterSkillData
- MonsterDropData
- MonsterLootTable
- MonsterElementData
- MonsterSpawnData
- MonsterAnimationData
- MonsterAudioData

### 7.14.3. Cấu trúc thư mục

```text
Assets/
└── _Project/
    ├── Monsters/
    │   ├── Data/
    │   │   ├── Normal/
    │   │   ├── Elite/
    │   │   ├── Advanced/
    │   │   └── Rare/
    │   ├── Prefabs/
    │   ├── Models/
    │   ├── Animations/
    │   ├── Materials/
    │   ├── Textures/
    │   ├── VFX/
    │   ├── Audio/
    │   ├── AI/
    │   ├── Skills/
    │   ├── Loot/
    │   └── Scripts/
    │       ├── Core/
    │       ├── AI/
    │       ├── Combat/
    │       ├── Movement/
    │       ├── Skills/
    │       ├── Spawn/
    │       ├── Drop/
    │       └── Utility/
    └── Systems/
        └── MonsterSystem/
```

---

## 7.15. HIỆU NĂNG VÀ TỐI ƯU

Vì game sử dụng môi trường 3D Semi-Open-World, số lượng quái vật có thể tăng đáng kể. Cần tối ưu ngay từ đầu.

- Object Pooling cho quái vật và Projectile.
- Không chạy AI đầy đủ với quái vật ở quá xa.
- LOD cho Model 3D.
- Culling cho Animation và VFX.
- Giới hạn số lượng quái hoạt động đồng thời.
- Tối ưu NavMesh và đường đi.
- Tái sử dụng các bộ AI và kỹ năng chung.
- Tối ưu Collider và Rigidbody.
- Giảm số lượng Particle System hoạt động cùng lúc.
- Chỉ tải dữ liệu, Animation và hiệu ứng cần thiết theo khu vực.
- Giảm tần suất cập nhật AI của các quái vật ở xa.
- Tránh tạo và hủy GameObject liên tục.

---

## 7.16. QUY TẮC THIẾT KẾ QUÁI VẬT

1. Mỗi chủng loài phải có ngoại hình dễ nhận diện.
2. Mỗi quái vật phải có hành vi chiến đấu đặc trưng.
3. Không chỉ tăng HP và ATK để tạo độ khó.
4. Quái vật cần có điểm yếu và cách đối phó.
5. Quái vật nguyên tố phải tương tác với hệ thống Elemental Reaction.
6. Quái vật Elite và Rare phải có cơ chế khác biệt thực sự.
7. Không biến mọi quái vật thành một phiên bản Boss thu nhỏ.
8. Mỗi khu vực phải có hệ sinh thái quái vật phù hợp.
9. Phần thưởng phải tương xứng với độ khó.
10. AI cần tạo cảm giác sinh vật đang sống trong thế giới, không chỉ chờ người chơi xuất hiện.
11. Các kỹ năng cần có tín hiệu nhận biết để người chơi có thể phản ứng.
12. Quái vật phải tương thích với hệ thống Damage, Element, Status Effect và Combat chung của game.
13. Các chỉ số, kỹ năng và tỷ lệ rơi vật phẩm phải có khả năng tùy chỉnh.
14. Không tạo miễn nhiễm tuyệt đối hoặc cơ chế khắc chế quá mức nếu không có lý do thiết kế rõ ràng.

---

## 7.17. DANH SÁCH HẠNG MỤC TRIỂN KHAI

### 7.17.1. Core System
- Monster Data & Stat System.
- Monster Classification System.
- Elemental Monster System.
- Monster Health System.
- Monster Damage System.

### 7.17.2. AI System
- Monster AI State Machine.
- Monster Detection & Aggro.
- Monster Movement & Navigation.
- Monster Combat AI.
- Monster Group AI.
- Monster Behavior System.

### 7.17.3. Combat System
- Monster Skill System.
- Monster Attack System.
- Monster Hit Reaction.
- Monster Stagger & Break.
- Monster Elemental Interaction.

### 7.17.4. World System
- Monster Spawn System.
- Monster Respawn System.
- Monster Population System.
- Monster Region System.
- Monster Patrol System.

### 7.17.5. Reward System
- Monster Drop System.
- Monster Loot Table.
- EXP Reward System.
- Monster Material System.

### 7.17.6. Visual & Audio System
- Monster Animation Controller.
- Monster VFX.
- Monster Audio.
- Monster Health Bar UI.
- Monster Target UI.
- Monster Codex.

### 7.17.7. Optimization & Testing
- Object Pooling.
- LOD & Culling.
- AI Optimization.
- Navigation Optimization.
- Combat Balance Testing.
- Drop Rate Testing.
- Performance Testing.

---

## 7.18. NGUYÊN TẮC TÍCH HỢP VỚI CÁC HỆ THỐNG KHÁC

Monster System hoạt động độc lập về dữ liệu và AI nhưng phải tương thích với các hệ thống nền tảng của ARCANE CHRONICLES.

Các hệ thống cần tích hợp:

- Character System: quản lý tương tác giữa người chơi và quái vật.
- Combat System: xử lý tấn công, phòng thủ và sát thương.
- Damage System: tính toán sát thương nhận vào.
- Element System: quản lý nguyên tố và phản ứng.
- Status Effect System: xử lý trạng thái bất lợi.
- Skill System: quản lý kỹ năng của quái vật.
- VFX Manager: hiển thị hiệu ứng.
- Audio Manager: quản lý âm thanh.
- Item System: xử lý vật phẩm rơi.
- Inventory System: nhận vật phẩm.
- EXP System: cộng kinh nghiệm.
- World System: quản lý khu vực và môi trường.
- Save System: lưu trạng thái những quái vật cần duy trì dữ liệu.

**Nguyên tắc kiến trúc:** Không viết lại các hệ thống Damage, Element, VFX, Audio và Item chỉ dành riêng cho quái vật. Hãy sử dụng các hệ thống chung để đảm bảo tính nhất quán và hạn chế trùng lặp code.

---

## 7.19. YÊU CẦU KIỂM THỬ

Trước khi hoàn thành Monster System, cần kiểm tra:

- Quái vật xuất hiện đúng khu vực.
- AI chuyển trạng thái chính xác.
- Quái vật phát hiện và truy đuổi người chơi đúng phạm vi.
- Quái vật có thể tấn công và nhận sát thương.
- Kỹ năng hoạt động đúng điều kiện.
- Elemental Reaction hoạt động chính xác.
- Hit Reaction và Stagger hoạt động đúng.
- Quái vật có thể chết và xử lý phần thưởng.
- Drop Table hoạt động đúng tỷ lệ.
- Respawn hoạt động đúng thời gian.
- Quái vật không vượt quá giới hạn khu vực.
- AI nhóm hoạt động đúng.
- Animation và VFX không bị lỗi.
- Không xảy ra lỗi khi có nhiều quái vật cùng hoạt động.
- Hiệu năng ổn định trong khu vực có mật độ quái cao.

---

## 7.20. ĐỊNH HƯỚNG CUỐI CÙNG

Monster System phải tạo nên một hệ sinh thái quái vật đa dạng, có chiều sâu và phù hợp với thế giới Elyndor.

Mỗi quái vật cần có:

- Chủng loài và ngoại hình riêng.
- Nguyên tố và đặc tính riêng.
- Bộ chỉ số phù hợp.
- Hành vi AI đặc trưng.
- Bộ kỹ năng chiến đấu riêng.
- Khu vực sinh sống phù hợp.
- Animation, VFX và Audio tương ứng.
- Phần thưởng và nguyên liệu riêng.

**Monster System không phải Boss System.** Quái vật thường, quái tinh anh, quái cao cấp và quái hiếm phải được thiết kế để tạo nên trải nghiệm khám phá, chiến đấu và phát triển nhân vật xuyên suốt thế giới mở, trong khi Boss System được quản lý riêng cho những trận chiến đặc biệt.

---

# 8. BOSS BATTLE

Tạo tối thiểu 3 boss:

Ignis, The Flame Sovereign.
Cryon, The Frozen Ancient.
Aetherion, The Void Dragon.

Mỗi boss có:

- Thiết kế ngoại hình 3D riêng.
- HP bar.
- Boss introduction.
- Ít nhất 5 kỹ năng.
- Telegraph attack.
- Phase transition.
- Ultimate attack.
- Death animation.
- Loot reward.

Boss phải có:

- Animation 3D riêng.
- Rig và skeleton phù hợp.
- AI chiến đấu.
- Target tracking.
- Attack range.
- Damage zone.
- Hit reaction.
- Stagger system.
- Phase transition.
- Các đòn tấn công đủ rõ để người chơi có thể né tránh.

Boss có thể sử dụng:

- Melee attacks.
- Ranged attacks.
- AoE attacks.
- Summoning.
- Elemental attacks.
- Ultimate attacks.

Aetherion cần có kích thước và chuyển động của một Void Dragon khổng lồ, với các đòn tấn công trên không và dưới mặt đất.

---

# 9. WORLD DESIGN

Tạo 4 khu vực:

Ashen Kingdom.
Frozen Abyss.
Stormspire Temple.
Abyssal Sanctum.

Mỗi khu vực có:

- Environment 3D riêng.
- Terrain riêng.
- Background và skybox riêng.
- Tileset / modular environment assets riêng.
- Lighting riêng.
- Ambient particles.
- Quái vật riêng.
- Mini boss.
- Final boss.
- Dungeon.
- NPC.
- Quest.
- Treasure.
- Secret area.

Yêu cầu:

- Các khu vực kết nối với nhau bằng hệ thống world map hoặc cổng dịch chuyển.
- Người chơi có thể khám phá theo nhiều hướng.
- Có địa hình cao thấp.
- Có đường đi bí mật.
- Có khu vực bị khóa và mở khóa thông qua tiến trình.
- Có các điểm lưu tiến trình.
- Có hệ thống Fast Travel.
- Có các địa điểm mang tính biểu tượng để tạo dấu ấn cho thế giới Elyndor.

Thiết kế từng khu vực với quy mô 3D hợp lý, không tạo một scene quá lớn gây ảnh hưởng đến hiệu năng.

---

# 10. UI/UX

Thiết kế giao diện Fantasy RPG:

Main Menu.
Character Selection.
Health Bar.
Mana Bar.
Stamina Bar.
Element Selection.
Skill Cooldown.
Ultimate Gauge.
Boss HP Bar.
Inventory.
Equipment.
Character Stats.
Quest Log.
World Map.
Fast Travel.
Pause Menu.
Settings.

Phong cách UI:

- Dark Fantasy.
- Ornate golden borders.
- Arcane symbols.
- Glowing buttons.
- Animated transitions.

HUD phải được bố trí phù hợp với góc nhìn Third-Person 3D.

Các yếu tố UI không được che khuất tầm nhìn nhân vật hoặc khu vực chiến đấu.

---

# 11. AUDIO

Xây dựng hệ thống âm thanh:

- Magic casting.
- Spell release.
- Explosion.
- Elemental impact.
- Boss roar.
- Character footsteps.
- Weapon impact.
- Dodge.
- Jump.
- Environmental sounds.
- Background music.
- Ambient environment.

Âm thanh phải có:

- Volume control.
- Music volume.
- SFX volume.
- Ambient volume.
- Audio Mixer.
- Được quản lý tập trung.

---

# 12. KIẾN TRÚC CODE

Sử dụng:

- Unity C#.
- Component-based architecture.
- ScriptableObject cho dữ liệu kỹ năng.
- Object Pooling cho VFX.
- Event-driven architecture khi phù hợp.

Tách biệt Gameplay, UI, Audio và VFX.

Tạo các hệ thống:

- PlayerController.
- ThirdPersonController.
- ThirdPersonCamera.
- PlayerCombat.
- ElementSystem.
- SkillSystem.
- ProjectileSystem.
- EnemyAI.
- BossAI.
- DamageSystem.
- HealthSystem.
- VFXManager.
- AudioManager.
- CameraController.
- UIManager.
- InventorySystem.
- EquipmentSystem.
- CharacterStats.
- QuestSystem.
- WorldManager.
- SaveSystem.

Các yêu cầu kỹ thuật bổ sung:

- Sử dụng CharacterController hoặc Rigidbody phù hợp với thiết kế chuyển động.
- Sử dụng Cinemachine nếu phù hợp.
- Sử dụng Animator Controller và Animation Blend Tree.
- Hỗ trợ Root Motion khi thích hợp.
- Tách biệt Input System và gameplay logic.
- Hỗ trợ New Input System.
- Hỗ trợ raycast và collision cho combat.
- Sử dụng NavMesh cho AI di chuyển.
- Có hệ thống tương tác với NPC và vật thể.
- Hỗ trợ lưu và tải tiến trình.

Code phải:

- Có cấu trúc rõ ràng.
- Không tạo class trùng lặp.
- Không để Missing References.
- Không có lỗi compile.
- Không lạm dụng Update().
- Có thể mở rộng thêm nguyên tố và kỹ năng.

---

# 13. UNITY EDITOR VÀ MCP

Bạn được phép sử dụng Unity MCP để tương tác trực tiếp với Unity Editor.

Trước tiên:

1. Kiểm tra project hiện tại.
2. Kiểm tra Unity version.
3. Kiểm tra Render Pipeline.
4. Đọc toàn bộ cấu trúc Assets.
5. Kiểm tra Scene, Prefabs, Materials và Scripts.
6. Kiểm tra Console.
7. Xác định các thành phần đã tồn tại.

Không phá hủy các tài nguyên có sẵn.

Nếu project đã có cấu trúc, hãy mở rộng thay vì tạo lại toàn bộ.

Ưu tiên sử dụng URP hoặc HDRP tùy theo Render Pipeline hiện tại và khả năng phần cứng. Không tự ý chuyển Render Pipeline nếu chưa đánh giá ảnh hưởng đến project.

---

# 14. QUY TRÌNH TRIỂN KHAI

Thực hiện theo từng giai đoạn:

PHASE 1 – FOUNDATION:

- Project structure.
- Third-person player movement.
- Camera follow.
- Camera rotation.
- Camera collision.
- Lock-on camera cơ bản.
- Environment 3D.
- Terrain.
- Basic combat.
- Basic enemy.
- Player animation.

PHASE 2 – MAGIC SYSTEM:

- 7 Elements.
- Skill framework.
- Projectile system.
- Damage system.
- Elemental reactions.

PHASE 3 – EPIC VFX:

- Magic circles.
- Elemental shaders.
- Spell casting.
- Explosions.
- Ultimate effects.
- Screen effects.
- 3D VFX integration.

PHASE 4 – ENEMIES & BOSSES:

- Enemy AI.
- Boss AI.
- Boss phases.
- Boss animations.
- Boss combat.

PHASE 5 – WORLD & UI:

- 4 khu vực 3D.
- Terrain và environment.
- Dungeons.
- NPC.
- Quests.
- Menus.
- HUD.
- Inventory.
- World Map.
- Fast Travel.

PHASE 6 – POLISH:

- Lighting.
- Audio.
- Animation blending.
- Performance.
- Optimization.
- Bug fixing.
- Gameplay balancing.

---

# 15. YÊU CẦU KIỂM TRA

Sau mỗi phase:

- Kiểm tra Console.
- Kiểm tra compile errors.
- Kiểm tra Missing References.
- Kiểm tra Prefab.
- Kiểm tra Scene.
- Kiểm tra gameplay thực tế.
- Kiểm tra FPS.
- Kiểm tra collision.
- Kiểm tra camera.
- Kiểm tra animation.
- Kiểm tra combat trong môi trường 3D.
- Kiểm tra hiệu năng khi xuất hiện nhiều VFX.

Không được tuyên bố hoàn thành nếu chưa kiểm tra.

---

# 16. QUY TẮC LÀM VIỆC

Không chỉ đưa ra kế hoạch hoặc giải thích lý thuyết.

Phải trực tiếp triển khai trong project.

Ưu tiên sử dụng Unity MCP để tạo và cấu hình tài nguyên.

Tạo code và assets cần thiết.

Không sử dụng placeholder nếu có thể tạo tài nguyên thực tế.

Không tạo hiệu ứng chỉ để đẹp mà không liên kết gameplay.

Không xóa hoặc ghi đè tài nguyên cũ khi chưa kiểm tra.

Nếu thiếu asset, hãy tạo asset procedural hoặc dùng tài nguyên hợp lệ.

Nếu thiếu animation hoặc model 3D, hãy tìm giải pháp tạo hoặc tích hợp asset phù hợp thay vì chỉ sử dụng capsule hoặc primitive làm nhân vật cuối cùng.

Không giả vờ đã test nếu chưa thực sự chạy test.

Ưu tiên tính nhất quán về phong cách đồ họa, animation, ánh sáng, shader và VFX trên toàn bộ project.

**BẮT ĐẦU:**

Trước tiên hãy phân tích project Unity hiện tại, báo cáo cấu trúc và Render Pipeline.

Sau đó triển khai PHASE 1 hoàn chỉnh, kiểm tra trực tiếp trong Unity Editor, rồi tiếp tục các phase tiếp theo.

Không được bỏ qua bước kiểm tra project hiện tại.

Không được tạo project mới hoặc xóa tài nguyên cũ khi chưa kiểm tra.

Ưu tiên hàng đầu:

1. GAMEPLAY 3D CHƠI ĐƯỢC.
2. THIRD-PERSON COMBAT MƯỢT MÀ VÀ CÓ CHIỀU SÂU.
3. MAGIC VFX HOÀNH TRÁNG.
4. THẾ GIỚI FANTASY 3D CÓ THỂ KHÁM PHÁ.
5. CHẤT LƯỢNG HÌNH ẢNH ĐỒNG NHẤT.
