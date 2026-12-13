@api
Feature: Space membership
  In order to collaborate in a space
  As a user
  I need to join spaces, and space managers need to add people

  Background:
    Given users:
      | name       | mail                   |
      | oa_manager | oa_manager@example.com |
      | oa_joiner  | oa_joiner@example.com  |
    And spaces:
      | title        | visibility |
      | Club House   | public     |
    And "oa_manager" is an administrator of the space "Club House"

  Scenario: A space manager adds a member
    Given I am logged in as "oa_manager"
    When I visit "group/node/%/admin/people/add-user" for the space "Club House"
    And I fill in "User name" with "oa_joiner"
    And I press "Add users"
    Then I should see "oa_joiner has been added to the group Club House"
    And "oa_joiner" should be a member of the space "Club House"

  Scenario: A user requests to join a public space
    Given I am logged in as "oa_joiner"
    When I visit "group/node/%/subscribe" for the space "Club House"
    And I press "Join"
    Then "oa_joiner" should have a pending membership in the space "Club House"

  Scenario: A member sees the space on their list of spaces
    Given "oa_joiner" is a member of the space "Club House"
    And I am logged in as "oa_joiner"
    When I visit "user"
    Then I should see "Club House"
