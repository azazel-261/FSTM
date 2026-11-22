#ifndef FSTM_FS_H
#define FSTM_FS_H
#include <string>
#include <map>

#include "snapshot.h"

namespace FSTM::Filesystem
{
    class Filesystem
    {
    public:
        std::map<std::string, std::string> latestFileIds;
        std::string get(const std::string &_filepath);
        void set(const std::string &_filePath, const std::string &_id);
        void set(const std::vector<std::string> &_filePaths, const std::string &_id);

        Filesystem();
        explicit Filesystem(std::map<std::string, std::string> _latestFileIds);

        static Filesystem loadYAML(const std::string &_data);
        [[nodiscard]] std::string emitYAML() const;

        static Filesystem fromSnapshot(const std::string &_repositoryPath, const Snapshots::Snapshot &_snapshot, const std::vector<std::string> &_snapshotParents);
        static Filesystem load(const std::string &_path);

        void write(const std::string &_snapshotPath) const;
    };
}

#endif //FSTM_FS_H
