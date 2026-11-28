#include "english/parameters/angle.inl"
namespace Gnik_luos {
    class Line {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
            #include "english/available/internal/function.inl"
    };
    using 线 = Line;
}
//路由装配:按脏标记定步骤,update 顺次跑步骤出顶点
#include "english/method/internal/router.inl"
#include "english/method/public/update.inl"
#include "english/method/internal/run.inl"
#include "english/method/internal/private_build_frame.inl"
#include "english/method/internal/private_miter.inl"
#include "english/method/internal/private_rotate.inl"
#include "english/method/internal/private_rotate_vector.inl"
#include "english/method/internal/private_box.inl"
#include "english/method/internal/private_rgba.inl"
//链式设置
#include "english/method/public/from.inl"
#include "english/method/public/to.inl"
#include "english/method/public/size.inl"
#include "english/method/public/rotation_point.inl"
#include "english/method/public/rotation.inl"
#include "english/method/public/rgba.inl"
#include "english/method/public/texture.inl"
#include "english/method/public/seal.inl"
//json 加载
#include "english/method/public/batch_load.inl"
//对外查询
#include "english/method/public/vertex.inl"
#include "english/method/public/segment_length.inl"
#include "english/method/public/face_mask.inl"
