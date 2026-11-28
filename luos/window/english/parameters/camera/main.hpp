#include "english/parameters/constant.inl"
#include "english/parameters/rotation_basis.inl"
namespace Gnik_luos {
    class Camera {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
        private:
            #include "english/available/internal/function.inl"
    };
}
#include "english/method/public/canvas_rect.inl"
#include "english/method/public/apply_default.inl"
#include "english/method/public/view_matrix.inl"
#include "english/method/public/projection_view_space.inl"
#include "english/method/public/view_projection.inl"
#include "english/method/public/ray_through_screen.inl"
#include "english/method/public/canvas_from_screen.inl"
#include "english/method/public/world_from_screen.inl"
#include "english/method/public/canvas_uv.inl"
#include "english/method/internal/aspect.inl"
#include "english/method/internal/rotation_basis.inl"
#include "english/method/internal/view_direction.inl"
#include "english/method/internal/perspective_matrix.inl"
#include "english/method/internal/orthographic_matrix.inl"
#include "english/method/internal/fit_distance.inl"
