/**
 * DDUI API - LSE 封装模块
 * 将 C++ 导出的 DDUI 函数封装为面向对象的链式 API
 * 
 * 用法与 Minecraft DDUI 框架保持一致：
 *   const { CustomForm, MessageBox, Observable } = require('./DDUIAPI');
 * 
 * @author 伊希娅
 * @version 1.0.0
 */

// ==================== 导入原生函数 ====================
let _Observable = null;
let _CustomForm = null;
let _MessageBox = null;
let hasAPI = false;

/** 回调注册计数器 */
let _callbackCounter = 0;

/** 回调命名空间 */
const CALLBACK_NS = "DDUI_LSE_Callbacks";

function safeImport(namespace, funcName) {
    try {
        if (!ll.hasExported(namespace, funcName)) return null;
        const fn = ll.import(namespace, funcName);
        return typeof fn === 'function' ? fn : null;
    } catch (e) {
        return null;
    }
}

function initializeAPI() {
    if (hasAPI) return true;
    try {
        _Observable = {
            create:           safeImport("DDUI_Observable", "create"),
            createString:     safeImport("DDUI_Observable", "createString"),
            createNumber:     safeImport("DDUI_Observable", "createNumber"),
            createBoolean:    safeImport("DDUI_Observable", "createBoolean"),
            setString:        safeImport("DDUI_Observable", "setString"),
            setNumber:        safeImport("DDUI_Observable", "setNumber"),
            setBoolean:       safeImport("DDUI_Observable", "setBoolean"),
            getString:        safeImport("DDUI_Observable", "getString"),
            getNumber:        safeImport("DDUI_Observable", "getNumber"),
            getBoolean:       safeImport("DDUI_Observable", "getBoolean"),
            getType:          safeImport("DDUI_Observable", "getType"),
            isClientWritable: safeImport("DDUI_Observable", "isClientWritable"),
            subscribe:        safeImport("DDUI_Observable", "subscribe"),
            unsubscribe:      safeImport("DDUI_Observable", "unsubscribe"),
            destroy:          safeImport("DDUI_Observable", "destroy"),
            destroyAll:       safeImport("DDUI_Observable", "destroyAll"),
            exists:           safeImport("DDUI_Observable", "exists"),
        };
        _CustomForm = {
            create:          safeImport("DDUI_CustomForm", "create"),
            addLabel:        safeImport("DDUI_CustomForm", "addLabel"),
            addDynamicLabel: safeImport("DDUI_CustomForm", "addDynamicLabel"),
            addButton:       safeImport("DDUI_CustomForm", "addButton"),
            addTextField:    safeImport("DDUI_CustomForm", "addTextField"),
            addDropdown:     safeImport("DDUI_CustomForm", "addDropdown"),
            addToggle:       safeImport("DDUI_CustomForm", "addToggle"),
            addSlider:       safeImport("DDUI_CustomForm", "addSlider"),
            addDivider:      safeImport("DDUI_CustomForm", "addDivider"),
            addSpacer:       safeImport("DDUI_CustomForm", "addSpacer"),
            setCloseButton:  safeImport("DDUI_CustomForm", "setCloseButton"),
            setOnClose:      safeImport("DDUI_CustomForm", "setOnClose"),
            show:            safeImport("DDUI_CustomForm", "show"),
            destroy:         safeImport("DDUI_CustomForm", "destroy"),
            destroyAll:      safeImport("DDUI_CustomForm", "destroyAll"),
            exists:          safeImport("DDUI_CustomForm", "exists"),
        };
        _MessageBox = {
            create:     safeImport("DDUI_MessageBox", "create"),
            setTitle:   safeImport("DDUI_MessageBox", "setTitle"),
            setBody:    safeImport("DDUI_MessageBox", "setBody"),
            setButton1: safeImport("DDUI_MessageBox", "setButton1"),
            setButton2: safeImport("DDUI_MessageBox", "setButton2"),
            setOnClose: safeImport("DDUI_MessageBox", "setOnClose"),
            show:       safeImport("DDUI_MessageBox", "show"),
            destroy:    safeImport("DDUI_MessageBox", "destroy"),
        };

        hasAPI = _Observable.create !== null && _CustomForm.create !== null;
        return hasAPI;
    } catch (e) {
        return false;
    }
}

/**
 * 注册一个 JS 回调到 RemoteCall，返回 [namespace, functionName]
 */
function registerCallback(callback) {
    if (typeof callback !== 'function') return ["", ""];
    const funcName = `cb_${++_callbackCounter}_${Date.now()}`;
    ll.export(callback, CALLBACK_NS, funcName);
    return [CALLBACK_NS, funcName];
}

// ==================== Observable 类型枚举 ====================
const ObservableType = {
    String:  0,
    Number:  1,
    Boolean: 2
};

// ==================== Observable 类 ====================

/**
 * Observable - 反应式数据封装
 * 
 * 用法：
 *   const name = Observable.create("Player", { clientWritable: true });
 *   name.setData("NewName");
 *   console.log(name.getData()); // "NewName"
 *   name.subscribe((newVal) => { ... });
 */
class Observable {
    constructor(id, type) {
        this._id = id;
        this._type = type;
    }

    /**
     * 创建 Observable
     * @param {string|number|boolean} defaultValue 默认值
     * @param {object} [options] 选项
     * @param {boolean} [options.clientWritable=false] 是否允许客户端写入
     * @returns {Observable}
     */
    static create(defaultValue, options = {}) {
        if (!hasAPI && !initializeAPI()) return null;
        const clientWritable = options.clientWritable === true;

        let id, type;
        if (typeof defaultValue === 'string') {
            type = ObservableType.String;
            id = _Observable.createString(defaultValue, clientWritable);
        } else if (typeof defaultValue === 'number') {
            type = ObservableType.Number;
            id = _Observable.createNumber(defaultValue, clientWritable);
        } else if (typeof defaultValue === 'boolean') {
            type = ObservableType.Boolean;
            id = _Observable.createBoolean(defaultValue, clientWritable);
        } else {
            return null;
        }

        return id >= 0 ? new Observable(id, type) : null;
    }

    /**
     * 获取当前值
     */
    getData() {
        switch (this._type) {
            case ObservableType.String:  return _Observable.getString(this._id);
            case ObservableType.Number:  return _Observable.getNumber(this._id);
            case ObservableType.Boolean: return _Observable.getBoolean(this._id);
        }
        return null;
    }

    /**
     * 设置值（自动触发订阅回调）
     */
    setData(value) {
        switch (this._type) {
            case ObservableType.String:  return _Observable.setString(this._id, String(value));
            case ObservableType.Number:  return _Observable.setNumber(this._id, Number(value));
            case ObservableType.Boolean: return _Observable.setBoolean(this._id, Boolean(value));
        }
        return false;
    }

    /**
     * 订阅值变化
     * @param {function} callback 回调函数，参数为新值
     * @returns {number} 订阅ID，用于取消订阅
     */
    subscribe(callback) {
        const [ns, fn] = registerCallback(callback);
        return _Observable.subscribe(this._id, ns, fn);
    }

    /**
     * 取消订阅
     */
    unsubscribe(subscriptionId) {
        return _Observable.unsubscribe(this._id, subscriptionId);
    }

    /**
     * 销毁 Observable
     */
    destroy() {
        return _Observable.destroy(this._id);
    }

    /**
     * 获取内部 ID（供表单绑定使用）
     */
    getId() {
        return this._id;
    }
}

// ==================== CustomFormBuilder 类 ====================

/**
 * CustomForm - DDUI 统一表单构建器
 * 
 * 用法（链式调用，与 DDUI API 一致）：
 *   CustomForm.create(player, "Settings")
 *       .label("General Settings")
 *       .textField("Name", nameObs, { description: "Your name" })
 *       .toggle("Music", musicObs)
 *       .slider("Volume", volumeObs, 0, 100, { step: 5 })
 *       .button("Save", () => save())
 *       .closeButton()
 *       .show()
 *       .then(() => { ... })
 *       .catch(e => { ... });
 */
class CustomFormBuilder {
    constructor(formId) {
        this._formId = formId;
        this._onCloseResolve = null;
        this._onCloseReject = null;
    }

    /**
     * 创建 CustomForm
     * @param {Player} player 玩家对象或玩家名
     * @param {string} title 表单标题
     */
    static create(player, title) {
        if (!hasAPI && !initializeAPI()) return null;
        const playerName = typeof player === 'string' ? player : player.name;
        const titleStr = typeof title === 'object' ? (title.translate || JSON.stringify(title)) : String(title);
        const formId = _CustomForm.create(playerName, titleStr);
        return formId >= 0 ? new CustomFormBuilder(formId) : null;
    }

    /**
     * 添加静态文本标签
     */
    label(text) {
        if (text instanceof Observable) {
            _CustomForm.addDynamicLabel(this._formId, text.getId());
        } else {
            const textStr = typeof text === 'object' ? (text.translate || JSON.stringify(text)) : String(text);
            _CustomForm.addLabel(this._formId, textStr);
        }
        return this;
    }

    /**
     * 添加按钮
     * @param {string} text 按钮文本
     * @param {function} [callback] 点击回调
     * @param {object} [options] 选项
     * @param {string} [options.tooltip] 提示文本
     * @param {Observable} [options.visible] 控制可见性的 Observable<boolean>
     * @param {Observable} [options.disabled] 控制禁用状态的 Observable<boolean>
     */
    button(text, callback, options = {}) {
        const textStr = typeof text === 'object' ? (text.translate || JSON.stringify(text)) : String(text);
        const [ns, fn] = callback ? registerCallback(callback) : ["", ""];
        const tooltip = options.tooltip || "";
        const visibleId = options.visible instanceof Observable ? options.visible.getId() : -1;
        const disabledId = options.disabled instanceof Observable ? options.disabled.getId() : -1;
        _CustomForm.addButton(this._formId, textStr, ns, fn, tooltip, visibleId, disabledId);
        return this;
    }

    /**
     * 添加文本输入框
     * @param {string} label 标签
     * @param {Observable} observable 绑定的 Observable<string>
     * @param {object} [options] 选项
     */
    textField(label, observable, options = {}) {
        const obsId = observable instanceof Observable ? observable.getId() : -1;
        _CustomForm.addTextField(this._formId, String(label), obsId,
            options.description || "", options.placeholder || "");
        return this;
    }

    /**
     * 添加下拉选择框
     * @param {string} label 标签
     * @param {Observable} observable 绑定的 Observable<number>
     * @param {Array} items 选项列表 [{label, value, description?}]
     */
    dropdown(label, observable, items) {
        const obsId = observable instanceof Observable ? observable.getId() : -1;
        const labels = items.map(i => i.label || "");
        const values = items.map(i => typeof i.value === 'number' ? i.value : 0);
        const descs = items.map(i => i.description || "");
        _CustomForm.addDropdown(this._formId, String(label), obsId, labels, values, descs);
        return this;
    }

    /**
     * 添加开关
     * @param {string} label 标签
     * @param {Observable} observable 绑定的 Observable<boolean>
     * @param {object} [options] 选项
     */
    toggle(label, observable, options = {}) {
        const obsId = observable instanceof Observable ? observable.getId() : -1;
        _CustomForm.addToggle(this._formId, String(label), obsId, options.description || "");
        return this;
    }

    /**
     * 添加滑块
     * @param {string} label 标签
     * @param {Observable} observable 绑定的 Observable<number>
     * @param {number} min 最小值
     * @param {number} max 最大值
     * @param {object} [options] 选项
     */
    slider(label, observable, min, max, options = {}) {
        const obsId = observable instanceof Observable ? observable.getId() : -1;
        const step = options.step || 1;
        _CustomForm.addSlider(this._formId, String(label), obsId, min, max, step,
            options.description || "");
        return this;
    }

    /**
     * 添加分隔线
     */
    divider() {
        _CustomForm.addDivider(this._formId);
        return this;
    }

    /**
     * 添加间距
     */
    spacer() {
        _CustomForm.addSpacer(this._formId);
        return this;
    }

    /**
     * 添加关闭按钮
     */
    closeButton() {
        _CustomForm.setCloseButton(this._formId);
        return this;
    }

    /**
     * 显示表单
     * @returns {Promise} 表单关闭时 resolve
     */
    show() {
        return new Promise((resolve, reject) => {
            const [ns, fn] = registerCallback((canceled) => {
                if (canceled) {
                    reject(new Error("Form canceled"));
                } else {
                    resolve();
                }
            });
            _CustomForm.setOnClose(this._formId, ns, fn);

            if (!_CustomForm.show(this._formId)) {
                reject(new Error("Failed to show form"));
            }
        });
    }

    /**
     * 销毁表单
     */
    destroy() {
        return _CustomForm.destroy(this._formId);
    }
}

// ==================== MessageBoxBuilder 类 ====================

/**
 * MessageBox - 简化的双键对话框
 * 
 * 用法：
 *   MessageBox.create(player)
 *       .title("Confirm")
 *       .body("Are you sure?")
 *       .button1("Yes")
 *       .button2("No")
 *       .show()
 *       .then(response => { ... });
 */
class MessageBoxBuilder {
    constructor(formId) {
        this._formId = formId;
    }

    static create(player) {
        if (!hasAPI && !initializeAPI()) return null;
        const playerName = typeof player === 'string' ? player : player.name;
        const formId = _MessageBox.create(playerName);
        return formId >= 0 ? new MessageBoxBuilder(formId) : null;
    }

    title(text) {
        const textStr = typeof text === 'object' ? (text.translate || JSON.stringify(text)) : String(text);
        _MessageBox.setTitle(this._formId, textStr);
        return this;
    }

    body(text) {
        const textStr = typeof text === 'object' ? (text.translate || JSON.stringify(text)) : String(text);
        _MessageBox.setBody(this._formId, textStr);
        return this;
    }

    button1(text, callback) {
        const [ns, fn] = callback ? registerCallback(callback) : ["", ""];
        _MessageBox.setButton1(this._formId, String(text), ns, fn);
        return this;
    }

    button2(text, description, callback) {
        if (typeof description === 'function') {
            callback = description;
            description = "";
        }
        const [ns, fn] = callback ? registerCallback(callback) : ["", ""];
        _MessageBox.setButton2(this._formId, String(text), description || "", ns, fn);
        return this;
    }

    show() {
        return new Promise((resolve, reject) => {
            const [ns, fn] = registerCallback((selection) => {
                resolve({ selection });
            });
            _MessageBox.setOnClose(this._formId, ns, fn);

            if (!_MessageBox.show(this._formId)) {
                reject(new Error("Failed to show MessageBox"));
            }
        });
    }

    destroy() {
        return _MessageBox.destroy(this._formId);
    }
}

// ==================== 初始化 ====================
initializeAPI();

// ==================== 导出 ====================
module.exports = {
    Observable,
    CustomForm: CustomFormBuilder,
    MessageBox: MessageBoxBuilder,
    ObservableType,
    isAvailable: () => hasAPI,
    initialize: initializeAPI,
};
