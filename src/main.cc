#include <iostream>

#include "external/include/CLI11.hpp"
#include "include/commands.h"

#define  MACRO_SEARCH_FOR_REPOSITORY(_dest, _searchPath) try \
        { \
            (_dest) = findRepositoryPath((_searchPath)).string(); \
        } catch (const std::runtime_error &e) \
        { \
            std::cout << e.what() << std::endl; \
            return -1; \
        } \

using namespace FSTM;

std::filesystem::path findRepositoryPath(const std::filesystem::path& _path)
{
    std::filesystem::path absPath = std::filesystem::absolute(_path);
    while (!std::filesystem::exists(absPath / ".fstm"))
    {
        if (std::filesystem::equivalent(absPath, absPath.parent_path()))
        {
            throw std::runtime_error("Repository not found");
        }
        absPath = absPath.parent_path();
    }
    return absPath;
}

int main(int argc, char *argv[])
{
#ifdef DEBUG
    std::cout << "DEBUG MODE! DO NOT SHIP THIS EXECUTABLE" << std::endl;
#endif

#ifndef DEBUG
    CLI::App app {"FSTM - a small c++ VCS"};

    std::string repoPathArg = ".";
    app.add_option("-r,--repository", repoPathArg,
        "(OPTIONAL) Path to the repository, defaults to the current directory");

    CLI::App *init_command = app.add_subcommand("init",
        "Initialize a new repository");

    std::string message;
    std::string targetIdArg;
    CLI::App *snapshot_command = app.add_subcommand("snapshot", "Manage snapshots");
    CLI::App *snapshot_create_command = snapshot_command -> add_subcommand("create",
        "Create a snapshot");
    snapshot_create_command -> add_option("-m,--message", message,
        "(OPTIONAL) A description to attach to your snapshot");
    CLI::App *snapshot_travel_command = snapshot_command -> add_subcommand("travel", "Move in time to another snapshot");
    snapshot_travel_command -> add_option("id", targetIdArg, "The id of the destination snapshot");

    std::string pathArg;

    CLI::App *track_command = app.add_subcommand("track",
        "Track a file or directory, * for all files in the repository. Blacklisted files are excluded from this operation");
    track_command -> add_option("path", pathArg,
        "Path to the file or directory to be tracked") -> required();

    CLI::App *untrack_command = app.add_subcommand("untrack",
        "Untrack a file or directory, * for all files in the repository");
    untrack_command -> add_option("path", pathArg,
        "Path to the file or directory to be untracked") -> required();

    CLI::App *ignore_command = app.add_subcommand("blacklist",
        "Add a file or a folder to the blacklist, to prevent it from being tracked");
    ignore_command -> add_option("path", pathArg,
        "Path to the file or directory to be blacklisted") -> required();

    CLI::App *unignore_command = app.add_subcommand("unblacklist",
        "Remove a file or a folder from the blacklist");
    unignore_command -> add_option("path", pathArg,
        "Path to the file or directory to be removed from the blacklist") -> required();

    CLI::App *return_command = app.add_subcommand("return", "Reverts the entire filesystem workspace to the state of the current snapshot");

    std::string timelineNameArg;
    CLI::App *timeline_command = app.add_subcommand("timeline", "Work with timelines");

    CLI::App *timeline_create_command = timeline_command -> add_subcommand("create", "Creates a new timeline from the current snapshot");
    timeline_create_command -> add_option("name", timelineNameArg, "The name of the timeline that will be created") -> required();
    CLI::App *timeline_travel_command = timeline_command -> add_subcommand("travel", "Moves you to the latest snapshot in the timeline");
    timeline_travel_command -> add_option("name", timelineNameArg, "The name of the destination timeline") -> required();

    int timelineHistoryDepthArg = 15;
    CLI::App *timeline_history_command = timeline_command -> add_subcommand("history", "View historical changes in the current timeline");
    timeline_history_command -> add_option("-d,--depth", timelineHistoryDepthArg, "The maximum depth for the history");

    CLI::App *status_command = app.add_subcommand("status", "Display the current status of the repository");

    bool recursive = false;
    CLI::App *forget_command = app.add_subcommand("forget", "Delete the file specified from the current snapshot, treating it as deleted");
    forget_command -> add_flag("-r,--recursive", recursive,"Also \"forget\" the file in all the previous snapshots");
    forget_command -> add_option("path", pathArg, "Path to the file") -> required();

    CLI11_PARSE(app, argc, argv);

    if (*init_command)
    {
        return Commands::initCommand(repoPathArg);
    }

    if (*track_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::fileTrackCommand(repoPath, pathArg);
    }
    if (*untrack_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::fileUntrackCommand(repoPath, pathArg);
    }
    if (*ignore_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::fileBlacklistCommand(repoPath, pathArg);
    }
    if (*unignore_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::fileUnblacklistCommand(repoPath, pathArg);
    }
    if (*snapshot_create_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::snapshotCreateCommand(repoPath, message);
    }
    if (*snapshot_travel_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::snapshotTravelCommand(repoPath, targetIdArg);
    }
    if (*timeline_create_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::timelineCreateCommand(repoPath, timelineNameArg);
    }
    if (*timeline_travel_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::timelineTravelCommand(repoPath, timelineNameArg);
    }
    if (*timeline_history_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::timelineHistoryCommand(repoPath, timelineHistoryDepthArg);
    }
    if (*return_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::returnCommand(repoPath);
    }
    if (*status_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::statusCommand(repoPath);
    }
    if (*forget_command)
    {
        std::string repoPath;
        MACRO_SEARCH_FOR_REPOSITORY(repoPath, repoPathArg);
        return Commands::forgetCommand(repoPath, pathArg, recursive);
    }

    std::cout << "No command provided. Try using fstm --help for help" << std::endl;
    return 0;
#endif
}