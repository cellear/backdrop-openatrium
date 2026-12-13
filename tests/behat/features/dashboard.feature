@api
Feature: User dashboard
  In order to get back to my work
  As a user
  I need a dashboard that shows my spaces and my profile

  Background:
    Given users:
      | name      | mail                  |
      | oa_dash   | oa_dash@example.com   |
    And spaces:
      | title        | visibility |
      | My Workspace | private    |
      | Not Mine     | private    |
    And "oa_dash" is a member of the space "My Workspace"

  Scenario: The dashboard lists my spaces only
    Given I am logged in as "oa_dash"
    When I visit "user"
    Then the response status code should be 200
    And I should see "oa_dash"
    And I should see "My Workspace"
    And I should not see "Not Mine"

  Scenario: I can edit my profile
    Given I am logged in as "oa_dash"
    When I visit "user"
    And I click "Edit profile"
    Then the response status code should be 200
    And I should see "E-mail address"
