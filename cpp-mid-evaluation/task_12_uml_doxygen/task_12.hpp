#pragma once

enum class WorkflowState {
    Idle,
    Running,
    Completed,
    Failed
};

class Workflow
{
public:
    WorkflowState state() const;
    bool start();
    bool complete();
    bool fail();

private:
    WorkflowState state_{WorkflowState::Idle};
};

namespace WithDoxygen
{
    
    /**
     * \brief A one-shot workflow state machine.
     *
     * \details A workflow can start only once. A running workflow can complete or fail;
     * terminal states cannot be changed. Transition methods never throw: an invalid
     * transition is reported by returning \c false and leaves the state unchanged.
     *
     * \par Example
     * \code{.cpp}
     * Solution::Workflow w;
     * w.start();    // Idle -> Running
     * w.complete(); // Running -> Completed
     * w.fail();     // returns false, state stays Completed
     * \endcode
     *
     * \note Not thread-safe; synchronize externally when sharing an instance.
     */
    class Workflow
    {
    public:
        /**
         * \brief Returns the current state without changing it.
         * \return The current WorkflowState.
         */
        WorkflowState state() const;

        /**
         * \brief Starts the workflow.
         * \pre The workflow is expected to be in WorkflowState::Idle.
         * \post On success the state is WorkflowState::Running.
         * \retval true  The workflow was idle and is now running.
         * \retval false The workflow was not idle; the state is unchanged.
         */
        bool start();

        /**
         * \brief Completes a running workflow.
         * \post On success the state is WorkflowState::Completed (terminal).
         * \retval true  The workflow was running and is now completed.
         * \retval false The workflow was not running; the state is unchanged.
         */
        bool complete();

        /**
         * \brief Fails a running workflow.
         * \post On success the state is WorkflowState::Failed (terminal).
         * \retval true  The workflow was running and is now failed.
         * \retval false The workflow was not running; the state is unchanged.
         */
        bool fail();

    private:
        WorkflowState state_{WorkflowState::Idle}; ///< Current lifecycle state.
    };
}