#include <pspkernel.h>
#include <pspdisplay.h>
#include <pspctrl.h>
#include <pspgu.h>
#include <pspgum.h>
#include <math.h>

PSP_MODULE_INFO("Petualangan Desa", 0, 1, 0);
PSP_MAIN_THREAD_ATTR(THREAD_ATTR_USER);

#define BUF_WIDTH 512
#define SCREEN_WIDTH 480
#define SCREEN_HEIGHT 272

static unsigned int __attribute__((aligned(16))) display_list[262144];

typedef struct {
    unsigned int color;
    float x, y, z;
} Vertex;

static float player_x = 0.0f;
static float player_z = 1.0f;

static const Vertex ground[] = {
    {0xFF477D36, -12.0f, -1.0f, -12.0f},
    {0xFF477D36,  12.0f, -1.0f, -12.0f},
    {0xFF477D36,  12.0f, -1.0f,  12.0f},
    {0xFF477D36, -12.0f, -1.0f, -12.0f},
    {0xFF477D36,  12.0f, -1.0f,  12.0f},
    {0xFF477D36, -12.0f, -1.0f,  12.0f}
};

static const Vertex house_body[] = {
    {0xFFB7A17B,-1,-1,-1}, {0xFFB7A17B, 1,-1,-1}, {0xFFB7A17B, 1, 1,-1},
    {0xFFB7A17B,-1,-1,-1}, {0xFFB7A17B, 1, 1,-1}, {0xFFB7A17B,-1, 1,-1},
    {0xFF9E8765,-1,-1, 1}, {0xFF9E8765, 1, 1, 1}, {0xFF9E8765, 1,-1, 1},
    {0xFF9E8765,-1,-1, 1}, {0xFF9E8765,-1, 1, 1}, {0xFF9E8765, 1, 1, 1},
    {0xFFD0B58A,-1,-1,-1}, {0xFFD0B58A,-1, 1,-1}, {0xFFD0B58A,-1, 1, 1},
    {0xFFD0B58A,-1,-1,-1}, {0xFFD0B58A,-1, 1, 1}, {0xFFD0B58A,-1,-1, 1},
    {0xFF8F785C, 1,-1,-1}, {0xFF8F785C, 1,-1, 1}, {0xFF8F785C, 1, 1, 1},
    {0xFF8F785C, 1,-1,-1}, {0xFF8F785C, 1, 1, 1}, {0xFF8F785C, 1, 1,-1},
    {0xFFC6AD83,-1, 1,-1}, {0xFFC6AD83, 1, 1,-1}, {0xFFC6AD83, 1, 1, 1},
    {0xFFC6AD83,-1, 1,-1}, {0xFFC6AD83, 1, 1, 1}, {0xFFC6AD83,-1, 1, 1}
};

static const Vertex roof[] = {
    {0xFF63352A,-1.25f,1.0f,-1.2f}, {0xFF63352A,0.0f,2.0f,-1.2f}, {0xFF63352A,1.25f,1.0f,-1.2f},
    {0xFF75402D,-1.25f,1.0f, 1.2f}, {0xFF75402D,1.25f,1.0f, 1.2f}, {0xFF75402D,0.0f,2.0f, 1.2f},
    {0xFF804832,-1.25f,1.0f,-1.2f}, {0xFF804832,-1.25f,1.0f,1.2f}, {0xFF804832,0.0f,2.0f,1.2f},
    {0xFF804832,-1.25f,1.0f,-1.2f}, {0xFF804832,0.0f,2.0f,1.2f}, {0xFF804832,0.0f,2.0f,-1.2f},
    {0xFF573027,1.25f,1.0f,-1.2f}, {0xFF573027,0.0f,2.0f,1.2f}, {0xFF573027,1.25f,1.0f,1.2f},
    {0xFF573027,1.25f,1.0f,-1.2f}, {0xFF573027,0.0f,2.0f,-1.2f}, {0xFF573027,0.0f,2.0f,1.2f}
};

static const Vertex player_mesh[] = {
    // BADAN - baju biru
    {0xFF2876D0,-0.35f,-0.2f,-0.2f},
    {0xFF2876D0, 0.35f,-0.2f,-0.2f},
    {0xFF2876D0, 0.35f, 0.7f,-0.2f},
    {0xFF2876D0,-0.35f,-0.2f,-0.2f},
    {0xFF2876D0, 0.35f, 0.7f,-0.2f},
    {0xFF2876D0,-0.35f, 0.7f,-0.2f},

    {0xFF205DA8,-0.35f,-0.2f,0.2f},
    {0xFF205DA8,0.35f,0.7f,0.2f},
    {0xFF205DA8,0.35f,-0.2f,0.2f},
    {0xFF205DA8,-0.35f,-0.2f,0.2f},
    {0xFF205DA8,-0.35f,0.7f,0.2f},
    {0xFF205DA8,0.35f,0.7f,0.2f},

    // KEPALA
    {0xFFD9A477,-0.25f,0.7f,-0.2f},
    {0xFFD9A477,0.25f,0.7f,-0.2f},
    {0xFFD9A477,0.25f,1.15f,-0.2f},
    {0xFFD9A477,-0.25f,0.7f,-0.2f},
    {0xFFD9A477,0.25f,1.15f,-0.2f},
    {0xFFD9A477,-0.25f,1.15f,-0.2f},

    // RAMBUT
    {0xFF24201D,-0.27f,1.1f,-0.2f},
    {0xFF24201D,0.27f,1.1f,-0.2f},
    {0xFF24201D,0.27f,1.25f,0.2f},
    {0xFF24201D,-0.27f,1.1f,-0.2f},
    {0xFF24201D,0.27f,1.25f,0.2f},
    {0xFF24201D,-0.27f,1.25f,0.2f},

    // KAKI KIRI
    {0xFF252A32,-0.3f,-0.9f,-0.15f},
    {0xFF252A32,-0.05f,-0.9f,-0.15f},
    {0xFF252A32,-0.05f,-0.2f,-0.15f},
    {0xFF252A32,-0.3f,-0.9f,-0.15f},
    {0xFF252A32,-0.05f,-0.2f,-0.15f},
    {0xFF252A32,-0.3f,-0.2f,-0.15f},

    // KAKI KANAN
    {0xFF303640,0.05f,-0.9f,-0.15f},
    {0xFF303640,0.3f,-0.9f,-0.15f},
    {0xFF303640,0.3f,-0.2f,-0.15f},
    {0xFF303640,0.05f,-0.9f,-0.15f},
    {0xFF303640,0.3f,-0.2f,-0.15f},
    {0xFF303640,0.05f,-0.2f,-0.15f}
};

static void draw_mesh(const Vertex *mesh, int count, float x, float y, float z,
                      float sx, float sy, float sz) {
    ScePspFVector3 pos = {x, y, z};
    ScePspFVector3 scale = {sx, sy, sz};
    sceGumPushMatrix();
    sceGumTranslate(&pos);
    sceGumScale(&scale);
    sceGumDrawArray(GU_TRIANGLES,
        GU_COLOR_8888 | GU_VERTEX_32BITF | GU_TRANSFORM_3D,
        count, 0, mesh);
    sceGumPopMatrix();
}

int main(void) {
    sceCtrlSetSamplingCycle(0);
    sceCtrlSetSamplingMode(PSP_CTRL_MODE_DIGITAL);

    sceGuInit();
    sceGuStart(GU_DIRECT, display_list);
    sceGuDrawBuffer(GU_PSM_8888, (void*)0, BUF_WIDTH);
    sceGuDispBuffer(SCREEN_WIDTH, SCREEN_HEIGHT, (void*)0x88000, BUF_WIDTH);
    sceGuDepthBuffer((void*)0x110000, BUF_WIDTH);
    sceGuOffset(2048 - (SCREEN_WIDTH / 2), 2048 - (SCREEN_HEIGHT / 2));
    sceGuViewport(2048, 2048, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuDepthRange(65535, 0);
    sceGuScissor(0, 0, SCREEN_WIDTH, SCREEN_HEIGHT);
    sceGuEnable(GU_SCISSOR_TEST);
    sceGuEnable(GU_DEPTH_TEST);
    sceGuDepthFunc(GU_GEQUAL);
    sceGuFrontFace(GU_CW);
    sceGuShadeModel(GU_SMOOTH);
    sceGuDisable(GU_CULL_FACE);
    sceGuFinish();
    sceGuSync(0, 0);
    sceDisplayWaitVblankStart();
    sceGuDisplay(GU_TRUE);

    while (1) {
        SceCtrlData pad;
        sceCtrlReadBufferPositive(&pad, 1);

        if (pad.Buttons & PSP_CTRL_LEFT)  player_x -= 0.08f;
        if (pad.Buttons & PSP_CTRL_RIGHT) player_x += 0.08f;
        if (pad.Buttons & PSP_CTRL_UP)    player_z -= 0.08f;
        if (pad.Buttons & PSP_CTRL_DOWN)  player_z += 0.08f;

        if (player_x < -9.0f) player_x = -9.0f;
        if (player_x >  9.0f) player_x =  9.0f;
        if (player_z < -9.0f) player_z = -9.0f;
        if (player_z >  9.0f) player_z =  9.0f;

        sceGuStart(GU_DIRECT, display_list);
        sceGuClearColor(0xFF87BDEB);
        sceGuClearDepth(0);
        sceGuClear(GU_COLOR_BUFFER_BIT | GU_DEPTH_BUFFER_BIT);

        sceGumMatrixMode(GU_PROJECTION);
        sceGumLoadIdentity();
        sceGumPerspective(45.0f, 16.0f/9.0f, 0.5f, 100.0f);

        sceGumMatrixMode(GU_VIEW);
        sceGumLoadIdentity();
        ScePspFVector3 cam = {
    player_x, 6.0f, player_z + 12.0f
};
        ScePspFVector3 target = {
    player_x, 0.0f, player_z
};
        ScePspFVector3 up = {
    0.0f, 1.0f, 0.0f
};
        sceGumLookAt(&cam, &target, &up);

        sceGumMatrixMode(GU_MODEL);
        sceGumLoadIdentity();

        draw_mesh(ground, 6, 0, 0, 0, 1, 1, 1);
        draw_mesh(house_body, 30, 3.0f, 0.0f, -3.0f, 1.0f, 1.0f, 1.0f);
        draw_mesh(roof, 18, 3.0f, 0.0f, -3.0f, 1.0f, 1.0f, 1.0f);
        draw_mesh(player_mesh, 36, player_x, 0.0f, player_z, 1.0f, 1.0f, 1.0f);

        sceGuFinish();
        sceGuSync(0, 0);
        sceDisplayWaitVblankStart();
        sceGuSwapBuffers();
    }
    sceGuTerm();
    sceKernelExitGame();
    return 0;
}
