#pragma once
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/Mouse.hpp>

// =============================================================================
// TỆP CẤU HÌNH THÔNG SỐ CHUNG CỦA GAME (Core/Config.h)
// Tuân thủ quy tắc ReadMe của nhóm:
// - Tên biến/hằng bằng tiếng Anh rõ nghĩa, chú thích bằng tiếng Việt.
// - Tập trung toàn bộ thông số gameplay tại đây để dễ cân bằng và ghép code.
// =============================================================================
namespace Config {

    // -------------------------------------------------------------------------
    // 1. THÔNG SỐ BẢN ĐỒ & CỬA SỔ HIỂN THỊ (Khớp bảng phân công 24 x 18 ô)
    // -------------------------------------------------------------------------
    inline constexpr int MAP_COLS = 24;                 // Số cột của lưới bản đồ
    inline constexpr int MAP_ROWS = 18;                 // Số hàng của lưới bản đồ
    inline constexpr float TILE_SIZE = 40.0f;           // Kích thước mỗi ô vuông (pixel)
    inline constexpr float HUD_TOP_HEIGHT = 128.0f;      // Chiều cao thanh HUD phía trên bản đồ

    inline constexpr unsigned int WINDOW_WIDTH =
        static_cast<unsigned int>(MAP_COLS * TILE_SIZE); // 960 px
    inline constexpr unsigned int WINDOW_HEIGHT =
        static_cast<unsigned int>(MAP_ROWS * TILE_SIZE + HUD_TOP_HEIGHT); // 848 px
    inline constexpr unsigned int TARGET_FPS = 60;

    // -------------------------------------------------------------------------
    // 2. KỸ NĂNG PHÁ TƯỜNG (Dùng ở cả Màn 1 Sinh tồn & Màn 2 Đánh Boss)
    // Phụ trách: Huỳnh Nhựt Cường
    // -------------------------------------------------------------------------
    // Sử dụng phím E (ngón cái tay trái) để nổ phá tường tức thì khi tay lái WASD
    inline constexpr sf::Keyboard::Key WALL_BREAK_KEY = sf::Keyboard::Key::E;

    // Phá tường dùng 100% năng lượng của Snake, không cắt đốt.

    // Bán kính vùng nổ theo số ô tính từ đầu rắn: 1 ô mỗi phía => vùng 3 x 3 ô
    inline constexpr int WALL_BREAK_HALF_EXTENT = 1;

    // Kỹ năng phá tường KHÔNG CÓ thời gian hồi chiêu (0.0 giây) -> bấm nổ liên tục tức thì!
    inline constexpr float WALL_BREAK_COOLDOWN = 0.0f;

    // Giới hạn độ dài tối đa của rắn (khớp thông số module người chơi)
    inline constexpr int MAX_SNAKE_LENGTH = 12;

    // -------------------------------------------------------------------------
    // 2B. RÀNG BUỘC SINH TÁO & TỐC ĐỘ XUẤT HIỆN TƯỜNG NGẪU NHIÊN
    // - Táo tuyệt đối không xuất hiện sát mép / góc tường bao (cách rìa >= 2 ô).
    // - Táo ưu tiên xuất hiện ngẫu nhiên gần đầu rắn hơn (từ 2 đến 6 ô).
    // - Tường ngẫu nhiên mọc nhanh hơn và tăng tốc dần theo số táo đã ăn.
    // -------------------------------------------------------------------------
    inline constexpr int APPLE_BORDER_MARGIN = 2;          // Cấm sinh táo ở col < 2, col >= 22, row < 2, row >= 16
    inline constexpr int APPLE_MIN_DIST_FROM_HEAD = 2;     // Cách đầu rắn tối thiểu 2 ô (không mọc đè ngay mũi rắn)
    inline constexpr int APPLE_MAX_DIST_FROM_HEAD = 6;     // Ưu tiên mọc gần trong phạm vi 6 ô quanh đầu rắn
    inline constexpr int APPLE_MAX_ADJACENT_WALLS = 1;     // Không sinh táo ở góc hẹp có >= 2 tường kề sát

    inline constexpr float WALL_SPAWN_BASE_INTERVAL = 2.8f;
    inline constexpr float WALL_SPAWN_INTERVAL_3_APPLES = 2.0f;
    inline constexpr float WALL_SPAWN_INTERVAL_6_APPLES = 1.4f;
    inline constexpr float WALL_SPAWN_MIN_INTERVAL = 1.0f;
    inline constexpr float WALL_SPAWN_WARNING_DURATION = 0.5f;
    inline constexpr int MAX_INNER_WALLS = 30;
    inline constexpr int WALL_SAFE_HEAD_DISTANCE = 2;

    // -------------------------------------------------------------------------
    // 3. HỆ THỐNG NGẮM BẮN BOSS & SLOW MOTION (CHỈ MỞ Ở MÀN 2 - ĐÁNH BOSS)
    // Phụ trách: Huỳnh Nhựt Cường
    // -------------------------------------------------------------------------
    // Giữ Space hoặc bật/tắt bằng chuột phải; chuột trái khai hỏa
    inline constexpr sf::Mouse::Button AIM_TOGGLE_MOUSE_BUTTON = sf::Mouse::Button::Right;
    inline constexpr sf::Mouse::Button FIRE_SHOT_MOUSE_BUTTON = sf::Mouse::Button::Left;

    // Hệ số làm chậm thời gian thế giới khi đang ngắm: 5% tốc độ bình thường (timeScale = 0.05f)
    inline constexpr float SLOW_MOTION_FACTOR = 0.05f;
    inline constexpr float NORMAL_TIME_SCALE = 1.00f;

    // Bán kính vòng tròn ngắm tối đa quanh tâm đầu rắn: 5 ô
    inline constexpr float AIM_RANGE_TILES = 5.0f;
    inline constexpr float AIM_RANGE_PIXELS = AIM_RANGE_TILES * TILE_SIZE;

    // Sát thương gây ra cho Boss mỗi phát bắn trúng
    inline constexpr int BOSS_SHOT_DAMAGE = 15;

    // Số viên đạn tiêu hao cho mỗi phát bắn (kể cả trúng hay trượt / ngoài rìa 5 ô)
    inline constexpr int AMMO_COST_PER_SHOT = 1;

    // Giới hạn thời gian giữ ngắm mỗi lần (10.0 giây)
    inline constexpr float MAX_AIM_DURATION = 10.0f;

    // Thời gian hồi chiêu ngay sau khi bắn 1 viên hoặc thoát chế độ ngắm (5 giây)
    inline constexpr float AIM_COOLDOWN_DURATION = 5.0f;

    // -------------------------------------------------------------------------
    // 4. THÔNG SỐ MẶC ĐỊNH CỦA BOSS (Dùng đồng bộ giữa module Boss & Sandbox)
    // -------------------------------------------------------------------------
    inline constexpr int BOSS_MAX_HP = 100;             // Máu tối đa của Boss
    inline constexpr int BOSS_SIZE_TILES = 2;           // Kích thước Boss: 2 x 2 ô

} // namespace Config

#include "SfmlCompat.h"

// ============================================================================
// File: Core/Config.h
// Mô tả: Lưu trữ toàn bộ các hằng số cân bằng game và cấu hình hệ thống.
//        Tuân thủ quy tắc: Namespace viết thường (config), hằng số viết hoa
//        ngăn cách bằng dấu gạch dưới (UPPER_SNAKE_CASE).
// ============================================================================

namespace config {

    // ------------------------------------------------------------------------
    // 1. CẤU HÌNH BẢN ĐỒ & CỬA SỔ (Đã thống nhất trong đề bài)
    // ------------------------------------------------------------------------
    constexpr int MAP_WIDTH = Config::MAP_COLS;               // Chiều rộng bản đồ: 24 ô
    constexpr int MAP_HEIGHT = Config::MAP_ROWS;              // Chiều cao bản đồ: 18 ô
    constexpr int TILE_SIZE = static_cast<int>(Config::TILE_SIZE);               // Kích thước mỗi ô: 40x40 pixel

    constexpr int WINDOW_WIDTH = Config::WINDOW_WIDTH;           // 24 * 40 = 960 pixel
    constexpr int WINDOW_HEIGHT = Config::WINDOW_HEIGHT;          // 18 * 40 + 128 (HUD) = 848 pixel
    constexpr int HUD_HEIGHT = static_cast<int>(Config::HUD_TOP_HEIGHT);              // Chiều cao vùng HUD trang trí
    constexpr int MAP_OFFSET_Y = HUD_HEIGHT;    // [ĐỀ XUẤT] Độ lệch trục Y để vẽ bản đồ ngay bên dưới HUD

    // ------------------------------------------------------------------------
    // 2. THÔNG SỐ CỦA RẮN - THÀNH VIÊN 2 (Đã thống nhất trong đề bài)
    // ------------------------------------------------------------------------
    constexpr int INITIAL_SNAKE_LENGTH = 3;     // Chiều dài ban đầu: 3 đốt
    constexpr int MAX_SNAKE_LENGTH = Config::MAX_SNAKE_LENGTH;        // Chiều dài tối đa: 12 đốt
    constexpr int INITIAL_LIVES = 3;            // Số mạng ban đầu: 3 mạng
    constexpr int MAX_LIVES = 3;                // Số mạng tối đa: 3 mạng
    constexpr float INVINCIBLE_DURATION = 1.5f; // Thời gian bất tử sau khi mất mạng: 1,5 giây

    // Các thông số chuyển động & hiển thị của rắn ([ĐỀ XUẤT] cân bằng gameplay)
    constexpr float DEFAULT_SNAKE_SPEED = 6.0f; // [ĐỀ XUẤT] Tốc độ di chuyển mặc định của rắn: 6 ô/giây
    constexpr float BLINK_INTERVAL = 0.12f;     // [ĐỀ XUẤT] Chu kỳ nhấp nháy khi bất tử: 0,12 giây/lần
    constexpr int SAFE_SPAWN_X = 5;             // [ĐỀ XUẤT] Tọa độ X mặc định khi khởi tạo/hồi sinh rắn
    constexpr int SAFE_SPAWN_Y = 9;             // [ĐỀ XUẤT] Tọa độ Y mặc định khi khởi tạo/hồi sinh rắn

    // ------------------------------------------------------------------------
    // 3. NĂNG LƯỢNG PHÁ TƯỜNG & ĐẠN - THÀNH VIÊN 2 & 4 (Đã thống nhất)
    // ------------------------------------------------------------------------
    constexpr int MAX_ENERGY = 100;             // Năng lượng tối đa để kích hoạt phá tường: 100%
    constexpr int INITIAL_ENERGY = 0;           // Năng lượng khởi đầu giai đoạn 1: 0%

    constexpr int MAX_AMMO = 5;                 // Sức chứa đạn tối đa trong giai đoạn 2: 5 viên
    constexpr int INITIAL_BOSS_PHASE_AMMO = 3;  // Số đạn cấp ban đầu khi bước vào giai đoạn đánh Boss: 3 viên

    // ------------------------------------------------------------------------
    // 4. HỆ THỐNG TÁO - THÀNH VIÊN 2 (Đã thống nhất trong đề bài)
    // ------------------------------------------------------------------------
    // Tỷ lệ xuất hiện của 3 loại táo (Tổng = 100%)
    constexpr int NORMAL_APPLE_RATE = 85;       // Táo đỏ (NormalApple): 85%
    constexpr int ENERGY_APPLE_RATE = 10;       // Táo xanh dương (EnergyApple): 10%
    constexpr int HEALTH_APPLE_RATE = 5;        // Táo vàng (HealthApple): 5%

    // Giá trị hồi phục / cộng thêm của từng loại táo
    constexpr int NORMAL_APPLE_GROWTH = 1;      // Táo đỏ tăng 1 đốt chiều dài
    constexpr int NORMAL_APPLE_ENERGY = 20;     // Táo đỏ tăng 20% năng lượng ở giai đoạn 1
    constexpr int NORMAL_APPLE_AMMO = 1;        // Táo đỏ tăng 1 viên đạn ở giai đoạn 2

    constexpr int HEALTH_APPLE_LIFE = 1;        // Táo vàng hồi 1 mạng (tối đa 3 mạng)

    constexpr int ENERGY_APPLE_ENERGY = 60;     // Táo xanh dương tăng 60% năng lượng ở giai đoạn 1
    constexpr int ENERGY_APPLE_AMMO = 3;        // Táo xanh dương tăng 3 viên đạn ở giai đoạn 2

    // Điều kiện chuyển từ Giai đoạn 1 sang Giai đoạn 2
    constexpr int APPLES_TO_BOSS_PHASE = 10;    // Ăn đủ 10 quả táo (tính tất cả các loại)

    // ------------------------------------------------------------------------
    // 5. THÔNG SỐ TƯỜNG & BOSS (Dùng để tham chiếu giao tiếp liên module)
    // ------------------------------------------------------------------------
    constexpr int MAX_INNER_WALLS = Config::MAX_INNER_WALLS;         // Giới hạn tối đa 30 ô tường bên trong
    constexpr int BOSS_SIZE_TILES = Config::BOSS_SIZE_TILES;          // Kích thước Boss: 2x2 ô
    constexpr int BOSS_MAX_HEALTH = Config::BOSS_MAX_HP;        // Máu tối đa của Boss: 100 HP
    constexpr int BULLET_DAMAGE = Config::BOSS_SHOT_DAMAGE;           // Mỗi phát bắn trúng gây 15 HP sát thương

    // ------------------------------------------------------------------------
    // 6. HÀM TIỆN ÍCH CHUYỂN ĐỔI TỌA ĐỘ LƯỚI <-> PIXEL DÙNG CHUNG
    // ------------------------------------------------------------------------
    // Chuyển tọa độ ô lưới (gridPosition) sang tọa độ pixel trên cửa sổ (pixelPosition)
    inline sf::Vector2f gridToPixel(const sf::Vector2i& gridPosition, bool includeHudOffset = true) {
        float offsetY = includeHudOffset ? static_cast<float>(MAP_OFFSET_Y) : 0.0f;
        return sf::Vector2f(
            static_cast<float>(gridPosition.x * TILE_SIZE),
            static_cast<float>(gridPosition.y * TILE_SIZE) + offsetY
        );
    }

    // Kiểm tra một tọa độ lưới có nằm trong vùng bên trong bản đồ (trừ tường viền ngoài) hay không
    inline bool isInsideInnerMap(const sf::Vector2i& gridPosition) {
        return gridPosition.x >= 1 && gridPosition.x < (MAP_WIDTH - 1) &&
               gridPosition.y >= 1 && gridPosition.y < (MAP_HEIGHT - 1);
    }

    // Kiểm tra một tọa độ lưới có chạm vào tường viền ngoài cố định hay không
    inline bool isBorderWall(const sf::Vector2i& gridPosition) {
        return gridPosition.x <= 0 || gridPosition.x >= (MAP_WIDTH - 1) ||
               gridPosition.y <= 0 || gridPosition.y >= (MAP_HEIGHT - 1);
    }

} // namespace config

namespace config {
    inline constexpr int BOSS_SIZE = Config::BOSS_SIZE_TILES;
    inline constexpr int BOSS_ENRAGED_THRESHOLD = 50;
    inline constexpr int BOSS_TELEPORT_SAFE_RADIUS = 3;
    inline constexpr float BOSS_WARNING_DURATION = 0.8f;
    inline constexpr float BOSS_ENRAGED_WARNING_DURATION = 0.6f;
    inline constexpr float BOSS_SPEED = 4.f;
    inline constexpr float BOSS_ENRAGED_SPEED = 5.f;
    inline constexpr int BOSS_ROLL_DISTANCE = 6;
    inline constexpr float WAVE_CHARGE_TIME = 5.f;
    inline constexpr float WAVE_STEP_TIME = 0.25f;
    inline constexpr int WAVE_MAX_RADIUS = 4;
    inline constexpr float BOSS_INCOMING_DURATION = 1.5f;
    inline constexpr float COUNTDOWN_DURATION = 3.f;
}
