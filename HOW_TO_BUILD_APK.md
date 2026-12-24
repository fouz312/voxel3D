# Voxel3D - how to build the APK and install it (complete beginner guide)

GitHub builds the app for you. You do not need Android Studio or any programming tools.

**You need**
- A free GitHub account.
- A computer for the upload (easiest), and an Android phone or tablet with **Android 8.0 or newer**.

## Step 1 - Unzip
1. Unzip `Voxel3D_v5_stage1.zip`. You get one folder called `proj`.
2. Show hidden files, because one folder starts with a dot (`.github`):
   - Windows: in File Explorer, **View -> Show -> Hidden items**.
   - Mac: in Finder, press **Cmd + Shift + .**

Inside `proj` you should see exactly this:

```
.github/        the instructions GitHub follows to build the app
scripts/        the build script and the app signing key
tests/          automatic checks that run before every build
main.cpp  game.h  art.h  art_ext.h  px.h  saveio.h
content.h  content_data.h  content_recipes.h
HOW_TO_BUILD_APK.md   CHANGELOG.md
```

## Step 2 - Make a repository
1. Go to github.com and sign in (or **Sign up**).
2. Press **+** (top right) -> **New repository**.
3. Name it `Voxel3D`.
4. Choose **Public** or **Private**. Both work. Public builds are free; private ones use your free monthly minutes. See the note about the signing key at the end.
5. Tick **Add a README file**, then press **Create repository**.

## Step 3 - Upload the files
1. In the repository press **Add file -> Upload files**.
2. Open the `proj` folder, select **everything inside it** (not `proj` itself), and drag it into the browser.
3. Wait for every upload bar to finish.
4. Press the green **Commit changes** button.

## Step 4 - Check that `.github` arrived
Click `.github`, then `workflows`. You should see `build-android.yml`.

If `.github` is **not** there, make the file by hand:
1. Press **Add file -> Create new file**.
2. In the name box type exactly: `.github/workflows/build-android.yml`
3. Copy everything in the box below and paste it into the large editing area.
4. Press **Commit changes**.

```yaml
name: Build Voxel3D Android APK

on:
  workflow_dispatch:      # run it by hand from the Actions tab

jobs:
  build-apk:
    runs-on: ubuntu-24.04
    timeout-minutes: 60
    steps:
      - uses: actions/checkout@v4

      - name: Logic tests (fail fast if the game rules are broken)
        run: |
          for t in test_logic test_content test_saves; do
            echo "=== $t ==="
            g++ -std=c++17 -O1 -I. tests/$t.cpp -o $t
            ./$t
          done

      - name: Set up Java 17
        uses: actions/setup-java@v4
        with:
          distribution: temurin
          java-version: '17'

      - name: Set up Android SDK
        uses: android-actions/setup-android@v3

      - name: Install SDK platform, build tools, NDK and CMake
        run: sdkmanager "platform-tools" "platforms;android-35" "build-tools;35.0.0" "cmake;3.22.1" "ndk;27.2.12479018"

      - name: Set up Gradle 8.9
        uses: gradle/actions/setup-gradle@v4
        with:
          gradle-version: '8.9'

      - name: Build the APK
        run: ./scripts/build_android.sh

      - name: Upload APK
        uses: actions/upload-artifact@v4
        with:
          name: Voxel3D-debug-apk
          path: android-app/app/build/outputs/apk/debug/app-debug.apk

      - name: Upload build logs (only if the build failed)
        if: failure()
        uses: actions/upload-artifact@v4
        with:
          name: Voxel3D-android-build-logs
          path: |
            android-app/app/build/reports/**
            android-app/app/.cxx/**/*.txt
            android-app/app/.cxx/**/*.log
          if-no-files-found: ignore
```

## Step 5 - Allow GitHub to build
Go to **Settings -> Actions -> General**, choose **Allow all actions and reusable workflows**, and press **Save**.

## Step 6 - Start the build
1. Open the **Actions** tab. If GitHub asks you to enable workflows, say yes.
2. On the left click **Build Voxel3D Android APK**.
3. Press **Run workflow**, then the green **Run workflow** button.
4. Wait. It usually takes 15-25 minutes. A green tick means it worked; a red X means it failed (see Step 10).

## Step 7 - Download the app
1. Click the finished run.
2. Scroll to the bottom, to **Artifacts**.
3. Press **Voxel3D-debug-apk**. It downloads as a zip.
4. Unzip it. Inside is `app-debug.apk`.

You can do this on the phone itself (signed in to GitHub in the browser), or download on the computer and copy the APK to the phone by cable or Google Drive.

## Step 8 - Install
1. On the phone, tap `app-debug.apk`.
2. If asked, allow this app (Files or your browser) to **install unknown apps**, then go back and tap the APK again.
3. If Play Protect warns you: **More details -> Install anyway**. The warning appears because the app is not from the Play Store.
4. Open **Voxel3D**. It plays in landscape and works offline.

## Step 9 - A 5-minute test
1. Make a new world in **Creative**.
2. Open the inventory and flip through the new pages of blocks and items.
3. Place stairs, fences, stained glass panes, flowers and a lantern. Put a slab on top of the same slab: it becomes a full block.
4. Close the app, open it again, and load the world. Your blocks should still be there.
5. In a new **Survival** world, find copper ore underground, smelt it, and craft copper tools.

Tell me anything that looks wrong: black or missing textures, wrong shapes, crashes, slowness. A screenshot helps a lot. The on-screen look has not been tested by anyone yet.

## Step 10 - If the build fails (red X)
1. Click the failed run, then **build-apk**.
2. Click the step with the red X.
3. Copy the last 60 lines (or take screenshots) and send them to me.
4. If there is a **Voxel3D-android-build-logs** artifact at the bottom of the run, send that too.

A first build can fail: I could not run the Android build myself.

## Step 11 - Installing a later version
1. Upload the new files the same way (Step 3). Files with the same name are replaced.
2. Run the workflow again (Step 6), download, and tap the new APK. Choose **Update**.

Do **not** uninstall the old app first: uninstalling deletes your worlds. Keep `scripts/voxel3d.keystore` unchanged; it is what lets the new version install over the old one.

**About the signing key:** `scripts/voxel3d.keystore` is a simple key for personal testing, with a public password. In a public repository anyone could copy it and sign an app that your phone would accept as an update. Only install APKs you built or downloaded from your own repository. It is not suitable for publishing on the Play Store.
