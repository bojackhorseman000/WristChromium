    // BEGIN WRIST_CHROMIUM_V1 — experimental Wear OS controls.
    private static final String WRIST_TAG = "wrist_chromium_v1";
    private boolean mWristSafeFrame;
    private int[] mWristOriginalPadding = new int[4];

    private int wristDp(float value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }

    private void installWristControls() {
        if (!getPackageManager().hasSystemFeature("android.hardware.type.watch")
                && !getResources().getConfiguration().isScreenRound()) return;
        android.view.View content = findViewById(android.R.id.content);
        if (!(content instanceof android.widget.FrameLayout)) return;
        android.widget.FrameLayout root = (android.widget.FrameLayout) content;
        if (root.findViewWithTag(WRIST_TAG) != null) return;
        mWristOriginalPadding = new int[] {root.getPaddingLeft(), root.getPaddingTop(),
                root.getPaddingRight(), root.getPaddingBottom()};

        android.widget.TextView menu = new android.widget.TextView(this);
        menu.setTag(WRIST_TAG);
        menu.setText("Web");
        menu.setTextSize(12);
        menu.setTextColor(android.graphics.Color.WHITE);
        menu.setGravity(android.view.Gravity.CENTER);
        menu.setContentDescription("Tarayıcı denetimleri");
        menu.setFocusable(true);
        menu.setClickable(true);
        android.graphics.drawable.GradientDrawable bg = new android.graphics.drawable.GradientDrawable();
        bg.setColor(0xff25364b);
        bg.setCornerRadius(wristDp(24));
        menu.setBackground(bg);
        menu.setElevation(wristDp(8));
        android.widget.FrameLayout.LayoutParams lp = new android.widget.FrameLayout.LayoutParams(
                wristDp(60), wristDp(44), android.view.Gravity.BOTTOM | android.view.Gravity.CENTER_HORIZONTAL);
        lp.bottomMargin = wristDp(12);
        root.addView(menu, lp);
        menu.setOnClickListener(v -> showWristMenu(root));
        root.addOnLayoutChangeListener((v, l, t, r, b, oldL, oldT, oldR, oldB) -> {
            if (mWristSafeFrame && (r-l != oldR-oldL || b-t != oldB-oldT)) {
                applyWristFrame(root);
            }
        });
    }

    private void applyWristFrame(android.widget.FrameLayout root) {
        int side = Math.min(root.getWidth(), root.getHeight());
        int inset = mWristSafeFrame ? (int) Math.ceil(side * 0.146447) : 0;
        int[] p = mWristOriginalPadding;
        root.setPadding(p[0]+inset, p[1]+inset, p[2]+inset, p[3]+inset);
    }

    private void showWristMenu(android.widget.FrameLayout root) {
        android.widget.ScrollView scroll = new android.widget.ScrollView(this);
        android.widget.LinearLayout panel = new android.widget.LinearLayout(this);
        panel.setOrientation(android.widget.LinearLayout.VERTICAL);
        panel.setPadding(wristDp(10), wristDp(4), wristDp(10), wristDp(4));
        scroll.addView(panel);
        android.app.Dialog dialog = new android.app.Dialog(this);
        dialog.requestWindowFeature(android.view.Window.FEATURE_NO_TITLE);
        dialog.setContentView(scroll);
        wristAction(panel, "Adres / Google ara", () -> { dialog.dismiss(); showWristAddress(); });
        wristAction(panel, "Geri", () -> { dialog.dismiss(); var tab = getActivityTab();
            if (tab != null && tab.canGoBack()) tab.goBack(); });
        wristAction(panel, "İleri", () -> { dialog.dismiss(); var tab = getActivityTab();
            if (tab != null && tab.canGoForward()) tab.goForward(); });
        wristAction(panel, "Yenile", () -> { dialog.dismiss(); var tab = getActivityTab();
            if (tab != null) tab.reload(); });
        wristAction(panel, "Google", () -> { dialog.dismiss(); wristNavigate("https://www.google.com/"); });
        wristAction(panel, mWristSafeFrame ? "Tam ekran alanı" : "Yuvarlak güvenli alan", () -> {
            dialog.dismiss(); mWristSafeFrame = !mWristSafeFrame; applyWristFrame(root);
        });
        wristAction(panel, "Kapat", dialog::dismiss);
        dialog.show();
        wristSizeDialog(dialog, 0.76f, 0.76f);
    }

    private void wristAction(android.widget.LinearLayout panel, String title, Runnable action) {
        android.widget.Button button = new android.widget.Button(this);
        button.setText(title);
        button.setAllCaps(false);
        button.setTextSize(12);
        button.setMinHeight(wristDp(48));
        panel.addView(button, new android.widget.LinearLayout.LayoutParams(-1, -2));
        button.setOnClickListener(v -> action.run());
    }

    private void wristSizeDialog(android.app.Dialog dialog, float w, float h) {
        android.view.Window window = dialog.getWindow();
        if (window == null) return;
        android.util.DisplayMetrics dm = getResources().getDisplayMetrics();
        int width = Math.round(dm.widthPixels * w);
        int height = h > 0 ? Math.round(dm.heightPixels * h) : -2;
        window.setLayout(width, height);
        window.setGravity(android.view.Gravity.CENTER);
    }

    private void showWristAddress() {
        android.widget.LinearLayout panel = new android.widget.LinearLayout(this);
        panel.setOrientation(android.widget.LinearLayout.VERTICAL);
        panel.setPadding(wristDp(8), wristDp(4), wristDp(8), wristDp(4));
        android.widget.EditText field = new android.widget.EditText(this);
        field.setSingleLine(true);
        field.setTextSize(14);
        field.setHint("Adres veya arama");
        field.setInputType(android.text.InputType.TYPE_CLASS_TEXT | android.text.InputType.TYPE_TEXT_VARIATION_URI);
        field.setImeOptions(android.view.inputmethod.EditorInfo.IME_ACTION_GO);
        panel.addView(field, new android.widget.LinearLayout.LayoutParams(-1, -2));
        android.app.Dialog dialog = new android.app.Dialog(this);
        dialog.requestWindowFeature(android.view.Window.FEATURE_NO_TITLE);
        dialog.setContentView(panel);
        Runnable submit = () -> {
            String text = field.getText().toString().trim();
            if (text.isEmpty()) return;
            dialog.dismiss(); wristNavigate(wristResolve(text));
        };
        wristAction(panel, "Git", submit);
        wristAction(panel, "İptal", dialog::dismiss);
        field.setOnEditorActionListener((v, action, event) -> {
            if (action == android.view.inputmethod.EditorInfo.IME_ACTION_GO) { submit.run(); return true; }
            return false;
        });
        dialog.show();
        wristSizeDialog(dialog, 0.80f, -1);
        android.view.Window window = dialog.getWindow();
        if (window != null) window.setSoftInputMode(android.view.WindowManager.LayoutParams.SOFT_INPUT_ADJUST_RESIZE
                | android.view.WindowManager.LayoutParams.SOFT_INPUT_STATE_ALWAYS_VISIBLE);
        field.requestFocus();
    }

    private static String wristResolve(String text) {
        String candidate = text;
        if (!candidate.matches("(?i)^https?://.*")
                && candidate.matches("(?i)^[a-z0-9-]+(?:\\.[a-z0-9-]+)+(?:[:/?#].*)?$")) {
            candidate = "https://" + candidate;
        }
        try {
            java.net.URI uri = new java.net.URI(candidate);
            String scheme = uri.getScheme();
            if (scheme != null && (scheme.equalsIgnoreCase("https") || scheme.equalsIgnoreCase("http"))
                    && uri.getHost() != null && uri.getRawUserInfo() == null) return candidate;
        } catch (java.net.URISyntaxException ignored) { }
        return "https://www.google.com/search?q=" + android.net.Uri.encode(text);
    }

    private void wristNavigate(String url) {
        var tab = getActivityTab();
        if (tab == null) {
            android.widget.Toast.makeText(this, "Önce bir sekme aç", android.widget.Toast.LENGTH_SHORT).show();
            return;
        }
        tab.loadUrl(new org.chromium.content_public.browser.LoadUrlParams(url));
    }
    // END WRIST_CHROMIUM_V1
