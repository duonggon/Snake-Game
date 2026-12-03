# Snake Breaker — bản tích hợp các thành viên 1–5

## Build trên Windows / MSYS2 UCRT64 (C++17, SFML 3)
Mở PowerShell tại thư mục có CMakeLists.txt. Dùng bản SFML được cài qua pacman, không trỏ tới bản GCC tải riêng.

```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S . -B build -G "MinGW Makefiles" -DSFML_DIR="C:/msys64/ucrt64/lib/cmake/SFML"
cmake --build build -j 8
ctest --test-dir build --output-on-failure
.\build\SnakeBreaker.exe
```

Nếu dùng thư mục build cũ từ Sandbox, xóa nó trước khi configure (không xóa mã nguồn). Không cần cài lại SFML nếu file cấu hình còn tồn tại. CMake tự sao chép Assets bên cạnh EXE. Hãy chạy từ PowerShell có PATH như trên để tìm DLL. SFML Audio cùng gói SFML 3. Font mặc định lấy từ Windows (Segoe UI/Arial); có thể dùng font của máy tại Assets/Fonts/game_font.ttf, không đóng gói font hệ thống.

## Gameplay và điều khiển
- Main Menu -> Play -> đếm ngược 3-2-1 -> sinh tồn. WASD hoặc mũi tên, không đảo 180°.
- Rắn 3 mạng, 3 đốt, tối đa 12 đốt, va chạm mất 1 mạng, hồi sinh an toàn và bất tử 1,5s. Giữ ngoại hình rắn từ ảnh người dùng.
- Táo đỏ 85%, xanh dương 10%, vàng 5%. Đỏ +1 đốt, +20 năng lượng; xanh +60; vàng +1 mạng (tối đa 3). Khi đánh Boss, đỏ cộng thêm 1 đạn, xanh cộng thêm 3, tối đa 5; vẫn cấp năng lượng để phá tường còn lại.
- E: nổ 3×3 khi năng lượng đạt 100%, tiêu hao năng lượng, không giảm chiều dài. Tường viền không phá được.
- Chỉ có tường viền lúc bắt đầu. Tường trong mọc từng ô, cảnh báo 0,5s. Chu kỳ 2,8s (0–2 táo), 2s (3–5), 1,4s (6–8), 1s (9+). Tối đa 30 tường. Kiểm tra vị trí lúc cảnh báo và lúc xuất hiện.
- Ăn đủ 10 táo: Boss Incoming 1,5s, dừng sinh tường và giữ nguyên tường đã có; giữ mạng/độ dài/năng lượng; cấp 3 đạn.
- Boss 100 HP, 2×2, cảnh báo -> lăn 4 hướng tối đa 6 ô -> dịch chuyển. Tốc độ 4 ô/s, cuồng nộ <=50 HP tốc độ 5 ô/s. Giữ sóng xung kích của thành viên 3. Boss không dịch chuyển lên tường/táo/rắn, lăn dừng trước tường. Nếu Boss lăn qua táo, táo chuyển vị trí hợp lệ.
- Giữ Space để ngắm (hoặc nhấn chuột phải bật/tắt), chuột trái bắn. Giữ slow motion 5%, tối đa 10 giây thực, hồi chiêu 5 giây như bản thành viên 4 trước. Bán kính 5 ô; mỗi phát 15 HP nếu đường bắn chạm hitbox Boss; kể cả bắn trượt vẫn tốn đạn. Cơ chế đường bắn của thành viên 4 được giữ, không mô phỏng chắn đạn bởi tường. Thả Space hoặc bắn xong sẽ thoát ngắm.
- Esc: tạm dừng / tiếp tục. Pause có Resume/Restart/Main Menu. Victory/Game Over có thống kê và Restart/Main Menu. Thời gian dừng khi pause/countdown/Boss Incoming.
- Test nhanh: chạy `.\build\SnakeBreaker.exe --boss-test`, Play rồi Tab để chuyển Boss. Tab không có tác dụng ở chế độ chơi thường. Có thể chờ một số tường mọc trước khi bấm Tab để kiểm tra giữ tường.

## Phân công và nguồn tích hợp
| Thành viên | Module | Thay đổi |
|---|---|---|
| 1 | Core, Game, Map, Wall | Tích hợp game loop thật, đồng nhất tọa độ, sinh tường và chuyển trạng thái. Wall dựa trên code Core có trong nhánh datle. |
| 2 | Player | Dùng Snake, Apple, NormalApple, HealthApple, EnergyApple, AppleSpawner thật của nhánh khoi; chuyển API SFML 2 sang 3, nối Combat interface, sprite, sửa hồi sinh dài và sinh táo gần rắn. |
| 3 | Enemy | Dùng Boss/RollingBoss/BossState/RollingBossRender từ nhánh datle; thêm tránh tường, rotation và adapter. Kích thước từ 3×3 trong nhánh datle về 2×2 theo đề bài và Sandbox. |
| 4 | Combat, Effects | Dùng code bản đã sửa chạy được trên máy người dùng; chuyển điều kiện phá tường sang năng lượng để tương thích module 2 và mẫu UI; giữ Slow Motion 5% và VFX. |
| 5 | UI, Audio | ZIP không có mã nguồn của thành viên 5, nhánh origin/hoang cũng chỉ có Core. Viết mới Menu/Button/HUD/GameStats và AudioManager dựa trên Mau-giao-dien.pptx. Âm thanh WAV tổng hợp mới, gồm 9 hiệu ứng và 2 bản nhạc lặp; không dùng bản nhạc của bên thứ ba. |

## Kiến trúc
`main.cpp` -> `Game` quản lý các module, input, game state, real/simulation delta time. `Snake` thực thi `ICombatPlayer`; `Map` thực thi `ICombatMap`; `BossCombatAdapter` bọc `RollingBoss` để thực thi `ICombatBoss`. Các module gọi qua interface, không chỉnh trực tiếp dữ liệu private của nhau. Entity là lớp trừu tượng chung của Snake/Apple/Boss/Wall; Apple và Boss được kế thừa; `Apple::onEat` đa hình. GameStats nhận thống kê từ CombatSystem; AudioManager nhận event.

## Kiểm thử
- `CombatLogicTests`: cơ chế bắn, năng lượng/nổ, hiệu ứng, time scale, rung, sinh tường.
- `IntegrationTests`: đối tượng Snake/Map/Boss/Apple thật; 26 điều kiện kiểm tra, gồm giữ tường ở Boss, hồi sinh 12 ô khác nhau, tường tối đa 30, Boss không chạm tường, tài nguyên và cuồng nộ.
- Hai bộ đã chạy đạt khi biên dịch với lớp mô phỏng API SFML tại môi trường kiểm tra (không phải SFML thật). CMake với SFML thật chưa thể chạy tại môi trường đó vì thiếu SFMLConfig.cmake. Cần build và chạy game thật trên máy Windows của bạn để xác nhận đồ họa, âm thanh, DLL, thao tác chuột/phím, và cân bằng gameplay. File ZIP chỉ gồm mã nguồn, không phải bản EXE.

## Gợi ý cân bằng
Mở `Core/Config.h`, chỉnh `WALL_SPAWN_BASE_INTERVAL`, `WALL_SPAWN_INTERVAL_3_APPLES`, `WALL_SPAWN_INTERVAL_6_APPLES`, `WALL_SPAWN_MIN_INTERVAL`, `WALL_SPAWN_WARNING_DURATION`. Giữ chu kỳ lớn hơn thời lượng cảnh báo. `SLOW_MOTION_FACTOR`, `MAX_AIM_DURATION`, `AIM_COOLDOWN_DURATION` chỉnh nhịp ngắm. Các mức mới là lựa chọn đề xuất theo góp ý người dùng, chưa test thực tế.
