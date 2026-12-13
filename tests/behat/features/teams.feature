@api
Feature: Teams
  In order to give a group of space members shared access
  As a space manager
  I need to create teams

  Background:
    Given users:
      | name       | mail                   |
      | oa_lead    | oa_lead@example.com    |
      | oa_dev     | oa_dev@example.com     |
    And spaces:
      | title    | visibility |
      | Product  | public     |
    And "oa_lead" is an administrator of the space "Product"
    And "oa_dev" is a member of the space "Product"

  Scenario: A space manager creates a team
    Given I am logged in as "oa_lead"
    When I visit the node "Product"
    And I visit "node/add/oa-team"
    And I fill in "Title" with "Developers"
    And I press "Publish"
    Then I should see "Team Developers has been created."

  Scenario: A team page lists its members
    Given the team "QA" in "Product" has the members "oa_dev"
    And I am logged in as "oa_lead"
    When I visit the node "QA"
    Then I should see "oa_dev"
