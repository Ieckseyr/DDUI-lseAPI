/**
 * DDUI API 使用示例 - LSE 脚本
 * 
 * 展示如何在 LSE 中使用 DDUI 风格的 API
 */

const { Observable, CustomForm, MessageBox } = require('../DDUIAPI');

// ==================== 示例1：简单操作菜单 ====================
function showMenu(player) {
    CustomForm.create(player, "主菜单")
        .label("请选择一个操作：")
        .spacer()
        .button("开始游戏", () => {
            player.tell("§a游戏开始！");
        })
        .button("设置", () => {
            showSettings(player);
        })
        .button("退出", () => {
            player.tell("§c再见！");
        })
        .show()
        .catch(e => log(e));
}

// ==================== 示例2：设置表单 ====================
function showSettings(player) {
    const username = Observable.create("", { clientWritable: true });
    const renderDistance = Observable.create(12, { clientWritable: true });
    const showParticles = Observable.create(true, { clientWritable: true });
    const language = Observable.create(0, { clientWritable: true });

    CustomForm.create(player, "设置")
        .textField("用户名", username, {
            description: "你的显示名称"
        })
        .slider("渲染距离", renderDistance, 2, 32, {
            step: 1,
            description: "更高的值可能影响性能"
        })
        .toggle("显示粒子效果", showParticles, {
            description: "显示粒子特效"
        })
        .dropdown("语言", language, [
            { label: "中文", value: 0 },
            { label: "English", value: 1 },
            { label: "日本語", value: 2 }
        ])
        .closeButton()
        .show()
        .then(() => {
            player.tell(`§a设置已保存！用户名: ${username.getData()}`);
            player.tell(`§a渲染距离: ${renderDistance.getData()}`);
            player.tell(`§a粒子效果: ${showParticles.getData() ? "开" : "关"}`);

            // 清理 Observable
            username.destroy();
            renderDistance.destroy();
            showParticles.destroy();
            language.destroy();
        })
        .catch(e => {
            // 清理
            username.destroy();
            renderDistance.destroy();
            showParticles.destroy();
            language.destroy();
        });
}

// ==================== 示例3：确认对话框 ====================
function showConfirmDialog(player) {
    MessageBox.create(player)
        .title("确认操作")
        .body("你确定要删除这个物品吗？此操作不可撤销。")
        .button1("删除")
        .button2("取消", "保留物品并关闭对话框")
        .show()
        .then((response) => {
            if (response.selection === 0) {
                player.tell("§c物品已删除！");
            } else {
                player.tell("§a操作已取消。");
            }
        })
        .catch(e => log(e));
}

// ==================== 示例4：实时更新表单 ====================
function showEntityMonitor(player) {
    const entityStatus = Observable.create("扫描中...");
    const statusMessage = Observable.create("");

    // 每4秒更新一次实体计数
    const intervalId = setInterval(() => {
        // 获取附近实体（LSE API）
        const entities = mc.getOnlinePlayers();
        entityStatus.setData(`当前在线 ${entities.length} 个玩家`);
    }, 4000);

    CustomForm.create(player, "实体监控")
        .spacer()
        .label(entityStatus) // 动态标签，自动更新
        .spacer()
        .button("刷新", () => {
            const entities = mc.getOnlinePlayers();
            statusMessage.setData(`已刷新，发现 ${entities.length} 个玩家`);
        })
        .spacer()
        .divider()
        .label(statusMessage)
        .closeButton()
        .show()
        .then(() => {
            clearInterval(intervalId);
            entityStatus.destroy();
            statusMessage.destroy();
        })
        .catch(e => {
            clearInterval(intervalId);
            entityStatus.destroy();
            statusMessage.destroy();
        });
}

// ==================== 示例5：动态控制按钮 ====================
function showDynamicForm(player) {
    const isAdvancedMode = Observable.create(false, { clientWritable: true });
    const isNotAdvancedMode = Observable.create(true);

    // 联动：当高级模式开启时，反转禁用状态
    isAdvancedMode.subscribe((newVal) => {
        isNotAdvancedMode.setData(!newVal);
    });

    CustomForm.create(player, "动态控制示例")
        .toggle("启用高级模式", isAdvancedMode)
        .spacer()
        .button("高级设置", () => {
            player.tell("§e打开高级设置...");
        }, {
            tooltip: "需要先启用高级模式",
            disabled: isNotAdvancedMode
        })
        .closeButton()
        .show()
        .then(() => {
            isAdvancedMode.destroy();
            isNotAdvancedMode.destroy();
        })
        .catch(e => {
            isAdvancedMode.destroy();
            isNotAdvancedMode.destroy();
        });
}

// ==================== 注册命令 ====================
mc.listen("onServerStarted", () => {
    const cmd = mc.newCommand("ddui", "DDUI 测试命令", PermType.Any);
    cmd.overload([]);
    cmd.setCallback((_cmd, origin, _output, _result) => {
        if (origin.player) {
            showMenu(origin.player);
        }
    });
    cmd.setup();
    log("[DDUI Example] 命令 /ddui 已注册");
});
