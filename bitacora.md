# KUser Porting Bitacora

This file documents the process of porting the KUser application to KDE Frameworks 5 and 6.

## Plan

1.  **Initial Setup and Planning:**
    *   Create a `bitacora.md` file to document the entire process, including the plan, progress, and any issues encountered.
    *   Analyze the existing codebase to identify all deprecated KDE4 components and their KF5/KF6 equivalents.
    *   Research the best practices for porting KDE applications to KF5 and KF6.

2.  **Port to KDE Frameworks 5:**
    *   Update the `CMakeLists.txt` file to use the modern CMake syntax and find the required KF5 packages.
    *   Port the source code to KF5, replacing all deprecated classes and functions.
    *   Get the application to compile and run in a KF5 environment.

3.  **Port to KDE Frameworks 6:** (On Hold)
    *   Update the `CMakeLists.txt` file again to find the required KF6 packages.
    *   Port the source code from KF5 to KF6.
    *   Get the application to compile and run in a KF6 environment.

4.  **Testing:**
    *   Create a basic test suite to ensure the application's core functionality is working.
    *   Expand the test suite to include unit tests for all major components.

5.  **CI/CD and Documentation:**
    *   Create a GitHub Actions workflow for continuous integration, running the tests on every push.
    *   Create a separate GitHub Actions workflow for continuous deployment, building and releasing the application on new tags.
    *   Update the `README.md` file with detailed instructions on how to build, install, and use the application on both KF5 and KF6.
    *   Keep the `bitacora.md` file updated throughout the entire process.

## Progress

### Initial Setup and Planning

*   [x] Created `bitacora.md` file.

### Port to KDE Frameworks 5

*   [x] Update `CMakeLists.txt` with a modern, feature-toggleable structure.
*   [x] Port source code. (In Progress)
    *   **November 9, 2025:** Encountered a persistent build loop related to a constructor mismatch for `KU_UserFiles` and `KU_GroupFiles`. The issue was incorrectly diagnosed as a missing header, leading to several failed build attempts. The root cause was identified and documented in `current_error.md`. This analysis unblocked the build process, which now fails due to missing UI-generated headers and the need for an explicit copy constructor in the `KU_User` class.
*   [ ] Compile and run.

### Port to KDE Frameworks 6 (On Hold)

**Work Done:**
*   The new `CMakeLists.txt` includes a `-DUSE_KF6=ON` option to easily switch the build to target KF6.
*   Source code guards (`#ifdef HAVE_KPIM_LDAP` and `#if QT_VERSION`) have been planned to handle API differences between KF5/KF6.

**Reason for Hold:**
*   A strategic decision was made to prioritize a stable, fully-functional KDE Frameworks 5 version before tackling the KF6 port. This approach reduces complexity, establishes a solid baseline for the next migration, and allows us to deliver a working application sooner.

**Future Plan:**
*   Once the KF5 version is complete, tested, and documented, work on the KF6 port will resume.
*   The development will happen in a separate branch, `origin/builds/KF6/version`, to keep it isolated from the stable KF5 branch (`origin/builds/KF5/version`).

### Testing

*   [ ] Create basic test suite.
*   [ ] Expand test suite.

### CI/CD and Documentation

*   [ ] Create CI workflow.
*   [ ] Create CD workflow.
*   [ ] Update `README.md`.
*   [x] Keep `bitacora.md` updated.
