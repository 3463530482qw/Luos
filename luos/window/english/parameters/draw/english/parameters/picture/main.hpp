namespace Gnik_luos {
    class Picture {
        public:
            #include "english/available/variable.inl"
        public:
            #include "english/available/function.inl"
        private:
            #include "english/available/internal/variable.inl"
            #include "english/available/internal/function.inl"
    };
    using 图片绘制 = Picture;
}
//链式设置
#include "english/method/public/from.inl"
#include "english/method/public/to.inl"
#include "english/method/public/rotation.inl"
#include "english/method/public/rotation_point.inl"
#include "english/method/public/rgba.inl"
#include "english/method/public/corner_rgba.inl"
#include "english/method/public/texture.inl"
#include "english/method/public/sheet.inl"
//路由装配:按脏标记定步骤,update 顺次跑步骤出顶点
#include "english/method/internal/router.inl"
#include "english/method/internal/run.inl"
//几何
#include "english/method/public/update.inl"
#include "english/method/internal/private_rotate.inl"
#include "english/method/internal/private_rotate_vector.inl"
#include "english/method/internal/private_quad.inl"
//json 加载
#include "english/method/public/batch_load.inl"
//对外查询
#include "english/method/public/vertex.inl"
