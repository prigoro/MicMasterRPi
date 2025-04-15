#include "scr_projects.h"

#define LOG_TAG "scr_projects.cpp"
#define DIR_PATH "/home/ihor/Projects" // Project's directory path
#define FILE_EXT ".mmp"                // Project's extention

#ifdef __cplusplus
extern "C" {
#endif

using namespace std;
namespace fs = std::filesystem;

/*************************************************
 *                  Screen Projects
 *************************************************/

lv_obj_t * _listOfFiles;
lv_obj_t * _LabelPath;

enum listOfFiles_item_type_t {
    ITM_BACK_BUTTON,
    ITM_DIRECTORY,
    ITM_FILE,
};

typedef struct struct_fileInfo_t
{
    bool selected;
    listOfFiles_item_type_t itemType;
    string fileName;
    string filePath;
    size_t fileSize;
} struct_fileInfo_t;

std::vector<struct_fileInfo_t> vectFilesList;

string current_path = DIR_PATH;

void cb_presets_btnBack(lv_event_t * e);
void cb_presets_BtnSave(lv_event_t * e);
void cb_presets_BtnNewFolder(lv_event_t * e);
void cb_presets_BtnDelete(lv_event_t * e);
void cb_presets_FilesListBtn(lv_event_t * e);

void build_files_list(std::vector<struct_fileInfo_t> * vectFilesListPtr);
void build_files_list_wrapper(void * user_data);
void list_files_and_directories(const std::string & path, std::vector<struct_fileInfo_t> * vectFilesListPtr);

// ******************************************
//                  Utilities
// ******************************************

// Getting the path to the parent directory
std::string getParentPath(const std::string & fullPath)
{
    size_t pos = fullPath.find_last_of('/');
    if(pos == std::string::npos) {
        return ""; // There is no parent path
    }
    return fullPath.substr(0, pos);
}

// Create a root folder for projects if it does not exist
bool create_directory_if_not_exists(const std::string & path, const std::string & dirName)
{
    LOG.FUNC(LOG_TAG, "create_directory_if_not_exists");

    string fullPath;

    if(dirName != "") {
        fullPath = path + "/" + dirName;
    } else {
        fullPath = path;
    }
    LOG.INFO(LOG_TAG, "fullPath: %s", fullPath.c_str());

    // Checking if the directory exists
    if(std::filesystem::exists(fullPath)) {
        LOG.INFO(LOG_TAG, "The directory already exists: %s", fullPath.c_str());
        return false;
    }

    // Create a directory
    if(std::filesystem::create_directory(fullPath)) {
        LOG.INFO(LOG_TAG, "Directory created successfully: %s", fullPath.c_str());
        return true;
    } else {
        LOG.ERR(LOG_TAG, "fullPath: %s", fullPath.c_str());
        return false;
    }
}

// *********************************************
//                  File manager
// *********************************************

// Project saving function
void save_file_th(const std::string & path, const std::string & filename)
{
    LOG.FUNC(LOG_TAG, "save_file_th");

    // ************************************
    // ----------- Open InputBox----------
    // ************************************

    gui_box_input.Open(TEXT_SCR_PRESETS_INPUT_BOX_NEW_FILE_TITLE, filename.c_str());

    // Start thread to handle user input and file operations
    std::thread([=]() {
        // Wait for gui_box_input to close
        while(gui_box_input.isOpen()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        // ************************************
        // Checking the result of gui_box_input
        // ************************************

        // If user clicked "OK" in the input box
        if(gui_box_input.getResult()) {
            LOG.DBG(LOG_TAG, "gui_box_input.getResult: true");

            // Get the file name entered by the user
            std::string file_name = gui_box_input.GetText();
            LOG.DBG(LOG_TAG, "gui_box_input.GetText: %s", file_name.c_str());

            // Forming the full path to the file
            std::string fullPath = path + "/" + file_name + FILE_EXT;
            LOG.DBG(LOG_TAG, "fullPath: %s", fullPath.c_str());

            // ************************************
            // If file exists, ask for confirmation
            // ************************************
            if(std::filesystem::exists(fullPath)) {
                // Pass the message safely
                auto * msg = new std::string("Save File?\n" + fullPath);

                // Open confirmation dialog asynchronously
                lv_async_call(
                    [](void * arg) {
                        std::string * message = static_cast<std::string *>(arg);
                        gui_box_dialog.Open("Saving", message->c_str());
                        delete message; // Free memory after use
                    },
                    msg);

                // Wait for the gui_box_dialog to open in the GUI thread
                while(!gui_box_dialog.isOpen()) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(1));
                }

                // Waiting for user action and closing gui_box_dialog
                while(gui_box_dialog.isOpen()) {
                    std::this_thread::sleep_for(std::chrono::milliseconds(10));
                }

                // Check user result in dialog (OK or Cancel)
                if(gui_box_dialog.getResult()) {
                    LOG.DBG(LOG_TAG, "gui_box_dialog.getResult: true");
                    // Delete existing file if user confirmed
                    std::filesystem::remove(fullPath);
                } else {
                    LOG.DBG(LOG_TAG, "gui_box_dialog.getResult: false");
                    return; // User canceled, exit thread
                }
            }

            // ************************************
            // If file does not exist, create it
            // ************************************
            if(!std::filesystem::exists(fullPath)) {
                LOG.DBG(LOG_TAG, "File: %s does not exist. Creating new file.", file_name.c_str());

                std::ofstream outFile(fullPath);

                if(!outFile) {
                    LOG.ERR(LOG_TAG, "Failed to open file for writing: %s", fullPath.c_str());
                    return; // Exit if file creation failed
                }

                // Writing sample content to the new file
                outFile << "Привет, мир!" << std::endl;
                outFile.close();
            }

            // ************************************
            // Verify file creation
            // ************************************
            if(std::filesystem::exists(fullPath)) {
                LOG.INFO(LOG_TAG, "File %s saved successfully!", fullPath.c_str());
            } else {
                LOG.ERR(LOG_TAG, "Error! The file %s was not saved!", fullPath.c_str());
            }
            // Refresh files list
            list_files_and_directories(current_path, &vectFilesList);
            lv_async_call(build_files_list_wrapper, &vectFilesList);
        }
    }).detach(); // Detach the thread to allow asynchronous execution
}

// Function for deleting files and directories
void delete_file_th()
{
    LOG.FUNC(LOG_TAG, "delete_file_th");

    // ***********************************************
    // Checking if the selected items are in the list
    // ***********************************************

    bool have_selected = false;
    for(int i = 0; i < vectFilesList.size(); i++) {
        if(vectFilesList[i].selected) {
            have_selected = true;
            break;
        }
    }

    if(have_selected) {
        LOG.DBG(LOG_TAG, "have_selected: true");
        gui_box_dialog.Open(TEXT_SCR_PRESETS_BOX_TITLE_DELETE, TEXT_SCR_PRESETS_BOX_MESSAGE_DELETE);
    } else {
        LOG.DBG(LOG_TAG, "have_selected: false");
        return;
    }

    // Start thread to handle user input and file operations
    std::thread([=]() {
        // Waiting for user action and closing gui_box_dialog
        while(gui_box_dialog.isOpen()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        std::string err_input;                  // Строка ошибки
        std::string title = "Filesystem error"; // Заголовок по умолчанию
        std::string message;                    //
        std::string reult_message = "";
        // Positive user response
        if(gui_box_dialog.getResult()) {
            LOG.DBG(LOG_TAG, "gui_box_dialog.getResult(): true");
            for(int i = 0; i < vectFilesList.size(); i++) {
                if(vectFilesList[i].selected) {
                    std::string fullPath = vectFilesList[i].filePath + "/" + vectFilesList[i].fileName;
                    LOG.DBG(LOG_TAG, "fullPath: %s", fullPath.c_str());

                    try {
                        if(std::filesystem::exists(fullPath)) {
                            if(std::filesystem::remove(fullPath)) {
                                LOG.DBG(LOG_TAG, "Item %s was deleted", fullPath.c_str());
                            } else {
                                LOG.ERR(LOG_TAG, "Failed to delete the item %s", fullPath.c_str());
                            }
                        } else {
                            LOG.ERR(LOG_TAG, "Item %s does not exist", fullPath.c_str());
                        }
                    } catch(const std::filesystem::filesystem_error & e) {
                        LOG.ERR(LOG_TAG, "%s", e.what());

                        err_input = e.what(); // Получаем строку ошибки

                        // Находим позицию второго двоеточия
                        size_t second_colon = err_input.find(':', err_input.find(':') + 1);
                        if(second_colon != std::string::npos) {
                            // Извлекаем часть после второго двоеточия
                            message = err_input.substr(second_colon + 1);
                            // Убираем начальные пробелы
                            message.erase(0, message.find_first_not_of(" "));
                        } else {
                            // Если структура строки неожиданная, используем оригинальное сообщение как есть
                            message = err_input;
                        }

                        // Упрощаем путь
                        size_t home_path_pos_one   = message.find("/");
                        size_t home_path_pos_three = message.find('/', message.find('/', home_path_pos_one + 1) + 1);

                        if(home_path_pos_one != std::string::npos && home_path_pos_three != std::string::npos) {
                            message.replace(home_path_pos_one, home_path_pos_three - home_path_pos_one, "");
                        } else {
                            // Если структура строки неожиданная, используем оригинальное сообщение как есть
                            message = err_input;
                        }

                        reult_message = reult_message + message + "\n";
                        // LOG.DBG(LOG_TAG, "reult_message: %s", reult_message.c_str());

                        // Открываем сообщение на GUI
                        gui_box_message.Open(title.c_str(), reult_message.c_str(), true);
                    }
                }
            }

            // Negative user response
        } else {
            LOG.DBG(LOG_TAG, "gui_box_dialog.getResult(): false");
            return;
        }


        // Refresh files list
        list_files_and_directories(current_path, &vectFilesList);
        lv_async_call(build_files_list_wrapper, &vectFilesList);
    }).detach(); // Detach the thread to allow asynchronous execution
}

// Directory creation function
void create_directory_th(const std::string & path, const std::string & dirname)
{
    LOG.FUNC(LOG_TAG, "create_directory");

    // ************************************
    // ----------- Open InputBox----------
    // ************************************

    gui_box_input.Open(TEXT_SCR_PRESETS_INPUT_BOX_NEW_DIR_TITLE, dirname.c_str());

    // Start thread to handle user input and directory operations
    std::thread([=]() {
        // Wait for gui_box_input to close
        while(gui_box_input.isOpen()) {
            std::this_thread::sleep_for(std::chrono::milliseconds(10));
        }

        // ************************************
        // Checking the result of gui_box_input
        // ************************************

        // If user clicked "OK" in the input box
        if(gui_box_input.getResult()) {
            LOG.DBG(LOG_TAG, "gui_box_input.getResult: true");

            // Get the directory name entered by the user
            std::string dir_name = gui_box_input.GetText();
            LOG.DBG(LOG_TAG, "gui_box_input.GetText: %s", dir_name.c_str());

            // Forming the full path to the directory
            std::string fullPath = path + "/" + dir_name;
            LOG.DBG(LOG_TAG, "fullPath: %s", fullPath.c_str());

            // ************************************
            // Check if the directory exists
            // If directory doesn't exist, create it
            // ************************************
            if(!std::filesystem::exists(fullPath)) {
                try {
                    std::filesystem::create_directories(fullPath); // Creates the directory if it doesn't exist
                    LOG.DBG(LOG_TAG, "Directory %s created successfully.", fullPath.c_str());
                } catch(const std::filesystem::filesystem_error & e) {
                    LOG.ERR(LOG_TAG, "Error creating directory: %s", e.what());
                    return; // Exit if directory creation fails
                }
            } else {
                gui_box_message.Open("Error creating directory:", "Directory already exists.", true);
                LOG.DBG(LOG_TAG, "Directory %s already exists.", fullPath.c_str());
            }
            // Refresh files list
            list_files_and_directories(current_path, &vectFilesList);
            lv_async_call(build_files_list_wrapper, &vectFilesList);
        }
    }).detach(); // Detach the thread to allow asynchronous execution
}

// Reading the list of files and directories to vectFilesList
void list_files_and_directories(const std::string & path, std::vector<struct_fileInfo_t> * vectFilesListPtr)
{
    LOG.FUNC(LOG_TAG, "list_files_and_directories");

    struct_fileInfo_t struct_fileInfo;

    // Checking if the specified path exists
    if(!fs::exists(path)) {
        LOG.ERR(LOG_TAG, "The specified path does not exist: %s", path.c_str());
        return;
    }
    vectFilesList.clear();

    if(path != DIR_PATH) {
        struct_fileInfo.selected = false;
        struct_fileInfo.itemType = ITM_BACK_BUTTON;
        struct_fileInfo.fileName = "...";
        struct_fileInfo.filePath = getParentPath(path);

        vectFilesListPtr->push_back(struct_fileInfo);
    }
    // Looping through all the elements in a directory
    for(const auto & entry : fs::directory_iterator(path)) {
        if(fs::is_directory(entry)) {
            struct_fileInfo.selected = false;
            struct_fileInfo.itemType = ITM_DIRECTORY;
            struct_fileInfo.fileName = entry.path().filename();
            struct_fileInfo.filePath = path;

            vectFilesListPtr->push_back(struct_fileInfo);
        }
    }

    // Looping through all the elements in a directory
    for(const auto & entry : fs::directory_iterator(path)) {
        if(fs::is_regular_file(entry)) {
            struct_fileInfo.selected = false;
            struct_fileInfo.itemType = ITM_FILE;
            struct_fileInfo.fileName = entry.path().filename();
            struct_fileInfo.filePath = path;

            vectFilesListPtr->push_back(struct_fileInfo);
        }
    }

    // Update Label text
    std::string labelPathStr = path;

    // Find the position of the second slash
    size_t firstSlashPos  = labelPathStr.find('/');
    size_t secondSlashPos = labelPathStr.find('/', firstSlashPos + 1); // Позиция второго '/'

    // If the second slash is found, cut off the line after it
    if(secondSlashPos != std::string::npos) {
        // Find the third slash
        size_t thirdSlashPos = labelPathStr.find('/', secondSlashPos + 1);

        if(thirdSlashPos != std::string::npos) {
            // Extract the substring starting from the third directory
            labelPathStr = labelPathStr.substr(thirdSlashPos + 1);
        }
    }
    lv_label_set_text(_LabelPath, labelPathStr.c_str());
}

// Building a list of files and directories in a graphical interface (_listOfFiles)
void build_files_list(std::vector<struct_fileInfo_t> * vectFilesListPtr)
{
    LOG.FUNC(LOG_TAG, "build_files_list");

    // Remove each element of the list
    lv_obj_t * child1;
    for(int i = lv_obj_get_child_count(_listOfFiles) - 1; i >= 0; i--) {
        child1 = lv_obj_get_child(_listOfFiles, i); // Get the i-th child object of the list
        lv_obj_del(child1);                         // Delete the object
    }

    // Check that the pointer is not null
    if(!vectFilesListPtr) {
        LOG.ERR(LOG_TAG, "vectFilesListPtr is null");
        return;
    }

    // Iterate through the elements of the list
    for(int i = 0; i < vectFilesListPtr->size(); i++) {
        int x_labelOffset = 0;

        // Create a file list element
        lv_obj_t * btn = lv_btn_create(_listOfFiles);
        lv_obj_add_event_cb(btn, cb_presets_FilesListBtn, LV_EVENT_SHORT_CLICKED, NULL);
        lv_obj_add_event_cb(btn, cb_presets_FilesListBtn, LV_EVENT_LONG_PRESSED, NULL);
        lv_obj_add_style(btn, &style_btn_list, 0);

        lv_obj_t * listButtonLabelInfo = lv_label_create(btn);

        // Determine the element type
        if((*vectFilesListPtr)[i].itemType == ITM_BACK_BUTTON) {
            x_labelOffset = 0;
        } else if((*vectFilesListPtr)[i].itemType == ITM_DIRECTORY) {
            // Create an icon for the directory
            lv_obj_t * listButtonLabelIcon = lv_label_create(btn);
            lv_label_set_text(listButtonLabelIcon, LV_SYMBOL_DIRECTORY);
            lv_obj_align(listButtonLabelIcon, LV_ALIGN_LEFT_MID, 0, 0);

            // Set the offset for the label
            x_labelOffset = 40;
        } else if((*vectFilesListPtr)[i].itemType == ITM_FILE) {
            x_labelOffset = 0; // Reset offset
        }

        // Set the text of the label
        lv_label_set_text(listButtonLabelInfo, (*vectFilesListPtr)[i].fileName.c_str());
        lv_obj_align(listButtonLabelInfo, LV_ALIGN_LEFT_MID, x_labelOffset, 0);

        // Set the button state depending on selected
        if((*vectFilesListPtr)[i].selected) {
            lv_obj_add_state(btn, LV_STATE_CHECKED);
        } else {
            lv_obj_remove_state(btn, LV_STATE_CHECKED);
        }
    }
}

// Wrapperr for lv_async_call
void build_files_list_wrapper(void * user_data)
{
    auto * vectFilesListPtr = static_cast<std::vector<struct_fileInfo_t> *>(user_data);
    build_files_list(vectFilesListPtr);
}

// *********************************************
//                 Callbacks
// *********************************************

void cb_presets_FilesListBtn(lv_event_t * e)
{
    lv_event_code_t evCode = lv_event_get_code(e);
    lv_obj_t * targetList  = static_cast<lv_obj_t *>(lv_event_get_target(e));
    uint8_t i;
    lv_obj_t * parent        = lv_obj_get_parent(targetList);
    lv_obj_t * currentButton = NULL;
    lv_obj_t * first_child;
    string fullPath;
    int currButt_id;

    switch(evCode) {
        case LV_EVENT_SHORT_CLICKED:
            LOG.DBG(LOG_TAG, "LV_EVENT_SHORT_CLICKED");

            // Get the current button id
            if(currentButton == targetList) {
                currentButton = NULL;
            } else {
                currentButton = targetList;
            }

            for(i = 0; i < lv_obj_get_child_count(parent); i++) {
                lv_obj_t * child = lv_obj_get_child(parent, i);
                if(child == currentButton) {
                    string fillPath = vectFilesList[i].filePath + "/" + vectFilesList[i].fileName;
                    currButt_id     = i;
                }
            }

            // Back to previous level
            if(vectFilesList[currButt_id].itemType == ITM_BACK_BUTTON && !vectFilesList[currButt_id].selected) {
                LOG.DBG(LOG_TAG, "ITM_BACK_BUTTON");
                current_path = vectFilesList[currButt_id].filePath;
                list_files_and_directories(current_path, &vectFilesList);
                build_files_list(&vectFilesList);
            }
            // Go to Directory if this item is not selected
            else if(vectFilesList[currButt_id].itemType == ITM_DIRECTORY && !vectFilesList[currButt_id].selected) {
                fullPath = vectFilesList[currButt_id].filePath + "/" + vectFilesList[currButt_id].fileName;
                LOG.DBG(LOG_TAG, "ID: %d - ITM_DIRECTORY: %s", currButt_id, fullPath.c_str());
                current_path = fullPath;
                list_files_and_directories(current_path, &vectFilesList);
                build_files_list(&vectFilesList);
            }
            // Open File if this item is not selected
            else if(vectFilesList[currButt_id].itemType == ITM_FILE && !vectFilesList[currButt_id].selected) {
                fullPath = vectFilesList[currButt_id].filePath + "/" + vectFilesList[currButt_id].fileName;
                LOG.DBG(LOG_TAG, "%d - ITM_FILE: %s", currButt_id, fullPath.c_str());
            }

            break;
        case LV_EVENT_LONG_PRESSED:
            LOG.DBG(LOG_TAG, "LV_EVENT_LONG_PRESSED");
            if(currentButton == targetList) {
                currentButton = NULL;
            } else {
                currentButton = targetList;
            }
            // parent = lv_obj_get_parent(targetList);
            for(i = 0; i < lv_obj_get_child_count(parent); i++) {
                lv_obj_t * child = lv_obj_get_child(parent, i);
                if(child == currentButton && vectFilesList[i].itemType != ITM_BACK_BUTTON) {
                    vectFilesList[i].selected = !vectFilesList[i].selected;
                } else {
                    // lv_obj_remove_state(child, LV_STATE_CHECKED);
                }
            }

            // parent = lv_obj_get_parent(targetList);
            for(i = 0; i < vectFilesList.size(); i++) {
                lv_obj_t * child2 = lv_obj_get_child(parent, i);
                if(vectFilesList[i].selected) {
                    lv_obj_add_state(child2, LV_STATE_CHECKED);
                } else {
                    lv_obj_remove_state(child2, LV_STATE_CHECKED);
                }
            }
            break;
        default: break;
    }
}

void cb_presets_btnBack(lv_event_t * e)
{
    LOG.FUNC(LOG_TAG, "cb_presets_btnBack");
    // current_path = DIR_PATH;
    gui_screen_MicsList.Open();
}

void cb_presets_BtnSave(lv_event_t * e)
{
    LOG.FUNC(LOG_TAG, "cb_presets_BtnSave");

    save_file_th(current_path, TEXT_SCR_PRESETS_DEFAULT_FILE_NAME);
    list_files_and_directories(current_path, &vectFilesList);
    build_files_list(&vectFilesList);
}

void cb_presets_BtnNewFolder(lv_event_t * e)
{
    LOG.FUNC(LOG_TAG, "cb_presets_BtnNewFolder");

    create_directory_th(current_path, TEXT_SCR_PRESETS_DEFAULT_DIR_NAME);
    list_files_and_directories(current_path, &vectFilesList);
    build_files_list(&vectFilesList);
}

void cb_presets_BtnDelete(lv_event_t * e)
{
    delete_file_th();
}

void cb_presets_BtnReserved(lv_event_t * e)
{
    LOG.FUNC(LOG_TAG, "cb_presets_BtnReserved");

    // led_spinner_stop();

    build_files_list(&vectFilesList);
}

// *********************************************
//              ScreenPresets Class
// *********************************************

ScreenPresets::ScreenPresets() {};

void ScreenPresets::Open()
{
    // ????????????????????????
    led_fill_color(0x2E51AE);

    create_directory_if_not_exists(DIR_PATH, "");
    // ????????????????????????

    lv_obj_t * currentScr = lv_scr_act();
    if(lv_obj_is_valid(currentScr)) {
        lv_obj_del(currentScr);
    }

    lv_obj_t * targetScr = lv_obj_create(NULL);

    // Creating a button "Back"
    lv_obj_t * btnBack = lv_btn_create(targetScr);
    lv_obj_add_event_cb(btnBack, cb_presets_btnBack, LV_EVENT_CLICKED, NULL);
    lv_obj_align(btnBack, LV_ALIGN_TOP_LEFT, 0, 0);
    lv_obj_add_style(btnBack, &style_header_buttons, 0);

    lv_obj_t * labelbtnBack = lv_label_create(btnBack);
    lv_label_set_text(labelbtnBack, LV_SYMBOL_LEFT);
    lv_obj_center(labelbtnBack);

    // Creating a header wrapper
    lv_obj_t * gui_headerWrap = lv_obj_create(targetScr);
    lv_obj_add_style(gui_headerWrap, &style_header_wrap, 0);
    lv_obj_set_width(gui_headerWrap, SCREEN_WIDTH - HEADER_BUTTONS_WIDTH - MAIN_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_obj_align_to(gui_headerWrap, btnBack, LV_ALIGN_OUT_RIGHT_MID, OBJECT_PADDING / 2, 0);

    // label - Preset Name
    _LabelPresetName = lv_label_create(gui_headerWrap);
    lv_obj_align(_LabelPresetName, LV_ALIGN_CENTER, 0, 0);

    // Creating a list of projects
    _listOfFiles = lv_list_create(targetScr);
    lv_obj_set_size(_listOfFiles, SCREEN_WIDTH - MAIN_BUTTONS_WIDTH - OBJECT_PADDING,
                    SCREEN_HEIGHT - SCRN_HEADER_HEIGHT - FOOTER_HEIGHT - OBJECT_PADDING * 2);
    lv_obj_align_to(_listOfFiles, btnBack, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);
    lv_obj_add_style(_listOfFiles, &style_list, 0);
    lv_obj_add_flag(_listOfFiles, LV_OBJ_FLAG_SCROLL_MOMENTUM);

    // Button "Save"
    lv_obj_t * btn_preset_new = lv_btn_create(targetScr);
    lv_obj_align(btn_preset_new, LV_ALIGN_TOP_RIGHT, 0, 0);
    lv_obj_add_event_cb(btn_preset_new, cb_presets_BtnSave, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset_new, &style_main_btns, 0);

    lv_obj_t * label = lv_label_create(btn_preset_new);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_SAVE TEXT_SCR_PRESETS_BTN_SAVE);

    // Button "New Folder"
    lv_obj_t * btn_preset_newFolder = lv_btn_create(targetScr);
    lv_obj_align_to(btn_preset_newFolder, btn_preset_new, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);
    lv_obj_add_event_cb(btn_preset_newFolder, cb_presets_BtnNewFolder, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset_newFolder, &style_main_btns, 0);

    label = lv_label_create(btn_preset_newFolder);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_DIRECTORY TEXT_SCR_PRESETS_BTN_NEW_FOLDER);

    // Button "Delete"
    lv_obj_t * btn_preset_delete = lv_btn_create(targetScr);
    lv_obj_align_to(btn_preset_delete, btn_preset_newFolder, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);
    lv_obj_add_event_cb(btn_preset_delete, cb_presets_BtnDelete, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset_delete, &style_main_btns, 0);
    // lv_obj_add_state(btn_preset_delete, LV_STATE_DISABLED);

    label = lv_label_create(btn_preset_delete);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_TRASH TEXT_SCR_PRESETS_BTN_DELETE);

    // Button "Reserved"
    lv_obj_t * btn_preset_Reserved = lv_btn_create(targetScr);
    lv_obj_align_to(btn_preset_Reserved, btn_preset_delete, LV_ALIGN_OUT_BOTTOM_LEFT, 0, OBJECT_PADDING);
    lv_obj_add_event_cb(btn_preset_Reserved, cb_presets_BtnReserved, LV_EVENT_CLICKED, NULL);
    lv_obj_add_style(btn_preset_Reserved, &style_main_btns, 0);

    label = lv_label_create(btn_preset_Reserved);
    lv_obj_center(label);
    lv_label_set_text(label, LV_SYMBOL_SD_CARD TEXT_SCR_PRESETS_BTN_RESERVED);

    // Creating a footer wrapper
    lv_obj_t * gui_footerWrap = lv_obj_create(targetScr);
    lv_obj_add_style(gui_footerWrap, &style_footer_wrap, 0);
    lv_obj_set_width(gui_footerWrap, SCREEN_WIDTH - MAIN_BUTTONS_WIDTH - OBJECT_PADDING);
    lv_obj_align_to(gui_footerWrap, _listOfFiles, LV_ALIGN_OUT_BOTTOM_LEFT, 0, 0);

    // Creating a path label
    _LabelPath = lv_label_create(gui_footerWrap);
    lv_obj_add_style(_LabelPath, &font_18, 0);
    lv_obj_align(_LabelPath, LV_ALIGN_LEFT_MID, OBJECT_PADDING * 4, 0);
    lv_obj_center(_LabelPath);
    lv_label_set_text(_LabelPath, "File path");

    // Load target screen
    lv_scr_load(targetScr);

    list_files_and_directories(current_path, &vectFilesList);
    build_files_list(&vectFilesList);
}

ScreenPresets gui_screen_Presets;

#ifdef __cplusplus
}
#endif