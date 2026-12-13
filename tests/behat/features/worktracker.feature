@api
Feature: Work tracker
  In order to track work
  As a space manager
  I need to create tasks, assign them and change their status

  Background:
    Given users:
      | name      | mail                  |
      | oa_pm     | oa_pm@example.com     |
      | oa_worker | oa_worker@example.com |
    And spaces:
      | title     | visibility |
      | Build Co  | public     |
    And "oa_pm" is an administrator of the space "Build Co"
    And "oa_worker" is a member of the space "Build Co"
    And the "Tasks Section" section "Tasks" in "Build Co"

  Scenario: A space manager creates and assigns a task
    Given I am logged in as "oa_pm"
    When I visit the node "Build Co"
    And I visit "node/add/oa-worktracker-task"
    And I fill in "Name" with "Fix the roof"
    And I select "Tasks" from "Section"
    And I select "oa_worker" from "Assigned to"
    And I select "High" from "Priority"
    And I fill in "Description" with "It leaks."
    And I press "Publish"
    Then I should see "Task Fix the roof has been created."
    And I should see "High"
    And I should see "Open"

  Scenario: The tasks section lists open tasks
    Given content in spaces:
      | type                | title        | space    | section | author |
      | oa_worktracker_task | Paint walls  | Build Co | Tasks   | oa_pm  |
    And I am logged in as "oa_worker"
    When I visit the node "Tasks"
    Then I should see "Paint walls"
