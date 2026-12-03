    #include "task_10.hpp"

#include <algorithm>
#include <map>
#include <utility>

namespace
{
    std::string toUpper(std::string value)
    {
        std::transform(value.begin(), value.end(), value.begin(), [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });
        return value;
    }

    class MemoryStorage final : public Storage
    {
    public:
        explicit MemoryStorage(bool uppercaseKeys)
            : uppercaseKeys_(uppercaseKeys)
        {
        }

        void put(std::string key, std::string value) override
        {
            data_[normalize(key)] = value;
        }

        std::optional<std::string> get(const std::string& key) const override
        {
            const auto it = data_.find(normalize(key));
            if (it == data_.end())
            {
                return std::nullopt;
            }

            return it->second;
        }

    private:
        std::string normalize(const std::string& key) const
        {
            return uppercaseKeys_ ? toUpper(key) : key;
        }

        bool uppercaseKeys_;
        std::map<std::string, std::string> data_;
    };
} // namespace

std::unique_ptr<Storage> MemoryStorageFactory::create() const
{
    return std::make_unique<MemoryStorage>(false);
}

std::unique_ptr<Storage> UppercaseStorageFactory::create() const
{
    return std::make_unique<MemoryStorage>(true);
}

StorageProxy::StorageProxy(std::unique_ptr<StorageFactory> factory)
    : factory_(std::move(factory))
{
}

void StorageProxy::put(std::string key, std::string value)
{
    backend().put(std::move(key), std::move(value));
}

std::optional<std::string> StorageProxy::get(const std::string& key) const
{
    return backend().get(key);
}

bool StorageProxy::initialized() const
{
    return static_cast<bool>(storage_);
}

Storage& StorageProxy::backend()
{
    return const_cast<Storage&>(static_cast<const StorageProxy*>(this)->backend());
}

const Storage& StorageProxy::backend() const
{
    if (!storage_)
    {
        storage_ = factory_->create();
    }

    return *storage_;
}
