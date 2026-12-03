# Snake Breaker – Ornate Edition

Bản này được sửa từ ZIP SnakeBreaker_TichHop_1-5(1).zip. Hình tham chiếu được tách thành texture HUD, nền hướng dẫn, nút, tường đá, gạch, sàn, vật phẩm và hình rắn. Các thông số HUD, hiệu ứng năng lượng, HP, thời gian, trạng thái ngắm và các nút vẫn được vẽ/điều khiển bằng C++/SFML.

## Thay đổi
- UI/HUD: HUD trang trí từ ảnh mẫu; xóa các số minh họa khỏi ảnh nền, cập nhật bằng số liệu thật. Thanh năng lượng và Boss HP động.
- UI/Menu: khung hướng dẫn có hoa văn, phím điều khiển và thông tin táo chính xác theo code, nút tương tác; menu/pause/kết quả đồng bộ màu.
- Core/Map: tile tường đá, tường phá được, nền và họa tiết góc. Không đổi logic sinh tường.
- Core/Game: nạp texture, render 3 loại táo; giữ nguyên các class xử lý gameplay.
- Assets: sprite đầu, thân, góc và đuôi được chuẩn hóa kích thước, hướng nối; có hình dự phòng nếu asset thiếu.
- Core/Config.h: HUD 128 px (trước 80), cửa sổ 960 x 848, lưới 24 x 18 và tile 40 px không đổi. Dùng cùng độ lệch tọa độ cho map/rắn/Boss/Combat.

## Build Windows (SFML 3.0.2, MSYS2 UCRT64 đã cài)
```powershell
$env:Path = "C:\msys64\ucrt64\bin;$env:Path"
cmake -S . -B build -G "MinGW Makefiles" -DSFML_DIR="C:/msys64/ucrt64/lib/cmake/SFML"
cmake --build build -j 8
.\build\SnakeBreaker.exe
```
Mở đúng thư mục Snake-Game trong bản ZIP mới. Giữ cả thư mục Assets; CMake tự sao chép assets sang build.

Test nhanh Boss: `.\build\SnakeBreaker.exe --boss-test` rồi Play và Tab.
Test logic: `ctest --test-dir build --output-on-failure`.

## Kiểm thử tại môi trường đóng gói
Đã kiểm tra cú pháp toàn bộ nguồn bằng g++ C++17 với lớp mock API SFML; hai bộ test logic đều đạt (26 kiểm tra tích hợp, 27 kiểm tra combat). Chưa có SFML 3 thật ở môi trường này nên chưa xác nhận build Windows hoặc render thực tế. Ảnh tham chiếu không phải ảnh chụp của bản build. Các hình trang trí được tái sử dụng/tách từ hình minh họa, bố cục giữ theo kích thước lưới thật nên không trùng tuyệt đối từng pixel với mẫu.
